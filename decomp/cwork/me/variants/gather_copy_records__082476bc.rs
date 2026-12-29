//! S865 stock function at 0x082476bc — Rust port (Task IR)
//! of the Task IJ readability rewrite in
//! `src/data/0824/data_fn_082476bc.c`, restated to the
//! Task IX idiom standard v2: the unaligned word/halfword
//! transfers of the shipped port become byte-array
//! reconstruction (`from_le_bytes` / `to_le_bytes` over
//! individually read bytes) — the read window crosses the
//! 6-byte source record boundary, so no source slice is
//! formed; the honest extent is bytes. Behaviour transcribed
//! statement by statement from the shipped port; proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IX /
//! adjudication-ix.json).
//!
//! Task ME (2026-12-29): two measured optimisations, both
//! behaviour-preserving and re-gated (RESULTS-ME). The
//! stores are `write_unaligned` word/halfword stores —
//! the C performs genuine unaligned stores to the
//! destination record, the shape v2 §1 keeps
//! `write_unaligned` for; the IX byte-loop stores lowered
//! to a stack temporary plus per-byte store loops
//! (~55 insns/iteration vs the C's ~14; LB snapshot 2
//! measured this port at 3.135x the C leg). And the
//! per-iteration remainder is stepped down incrementally
//! with wraparound instead of recomputed. Measured after
//! the fix: 0.8982x the C leg (emulator counts).

#![no_std]

const STATE_BASE: u32 = 0x1423AD10;
const RECORD_LEN: u32 = 6;
const EXPECTED_COUNT: u32 = 0x18;

#[inline(always)]
fn read_byte(addr: u32) -> u8 {
    unsafe { core::ptr::read(addr as *const u8) }
}

#[inline(always)]
fn read_volatile_byte(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Unaligned word store (Task ME fix candidate): the C
/// performs a genuine unaligned word store to the
/// destination record; idiom standard v2 §1 keeps
/// `write_unaligned` for exactly that shape.
#[inline(always)]
fn write_word_unaligned(addr: u32, value: u32) {
    unsafe { core::ptr::write_unaligned(addr as *mut u32, value) }
}

/// Unaligned halfword store; same shape as above.
#[inline(always)]
fn write_half_unaligned(addr: u32, value: u16) {
    unsafe { core::ptr::write_unaligned(addr as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn gather_copy_records__082476bc(dst_base: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let count = read_volatile_byte(STATE_BASE + 147) as u32;
    if count != EXPECTED_COUNT {
        return 0;
    }
    let seed = read_volatile_byte(STATE_BASE + 146) as u32;
    // dst descends from dst_base + 0x90 in 6-byte steps;
    // iteration k writes the block at dst_base + 0x90 -
    // 6*(k+1) and reads source record index (seed + 0x17 -
    // k) mod count, exactly as the C's descending loop.
    // The C computes the non-negative remainder of a
    // signed division per iteration; the dividend
    // (seed + 0x17 - k) is non-negative throughout
    // (seed <= 0xFF, k <= 0x17) and decreases by one per
    // step, so the remainder is the first step's
    // remainder stepped down with wraparound at zero —
    // the same values, computed incrementally (Task ME).
    let n0 = seed.wrapping_add(0x17);
    let mut src_index = ((n0 as i32).checked_rem(count as i32).unwrap_or(0) as u32) & 0xFF;
    for step in 0..count {
        let src = STATE_BASE.wrapping_add(RECORD_LEN.wrapping_mul(src_index));
        src_index = if src_index == 0 {
            count - 1
        } else {
            src_index - 1
        };
        let block = dst_base
            .wrapping_add(0x90)
            .wrapping_sub(RECORD_LEN.wrapping_mul(step + 1));
        let word = u32::from_le_bytes([
            read_byte(src + 2),
            read_byte(src + 3),
            read_byte(src + 4),
            read_byte(src + 5),
        ]);
        write_word_unaligned(block, word);
        let half = u16::from_le_bytes([read_byte(src + 6), read_byte(src + 7)]);
        write_half_unaligned(block + 4, half);
    }
    count
}
