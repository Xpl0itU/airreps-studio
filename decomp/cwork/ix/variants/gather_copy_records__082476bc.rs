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

#[inline(always)]
fn write_byte(addr: u32, value: u8) {
    unsafe { core::ptr::write(addr as *mut u8, value) }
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
    for step in 0..count {
        let n = seed.wrapping_add(0x17).wrapping_sub(step);
        // The C computes the non-negative remainder of a
        // signed division; checked_rem reproduces its total
        // behaviour (the divisor is the just-checked 0x18).
        let src_index = ((n as i32).checked_rem(count as i32).unwrap_or(0) as u32) & 0xFF;
        let src = STATE_BASE.wrapping_add(RECORD_LEN.wrapping_mul(src_index));
        let block = dst_base
            .wrapping_add(0x90)
            .wrapping_sub(RECORD_LEN.wrapping_mul(step + 1));
        let word = u32::from_le_bytes([
            read_byte(src + 2),
            read_byte(src + 3),
            read_byte(src + 4),
            read_byte(src + 5),
        ]);
        for (i, byte) in word.to_le_bytes().iter().enumerate() {
            write_byte(block + i as u32, *byte);
        }
        let half = u16::from_le_bytes([read_byte(src + 6), read_byte(src + 7)]);
        for (i, byte) in half.to_le_bytes().iter().enumerate() {
            write_byte(block + 4 + i as u32, *byte);
        }
    }
    count
}
