//! S865 stock function at 0x081dc5ec — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/081d/app_fn_081dc5ec.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully
//! traced (two chained callees produce a value whose
//! arithmetic-shift parity selects one of two table
//! words; the selected word's bits 16..19 are tested
//! against the bit named by the first argument), but
//! the test's meaning is not established, so the
//! entry keeps its fn_ name. The shift helpers are
//! the C's own, with ARM register-count semantics.

#![no_std]

extern "C" {
    fn ext_081dbae0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081dc5d8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Cell holding the table base.
const TABLE_BASE_CELL: u32 = 0x14206D88;
/// Byte offsets of the two selectable table words from
/// the table base.
const WORD_OFF_128: u32 = 128;
const WORD_OFF_172: u32 = 172;

/// Volatile word read at a raw address (the table base
/// cell and the selected entry are raw memory).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// The C's asr32 helper: arithmetic shift with the
/// count masked to a byte, saturating at the sign.
#[inline(always)]
fn asr32(v: u32, n: u32) -> u32 {
    let n = n & 0xFF;
    if n == 0 {
        v
    } else if n < 32 {
        ((v as i32) >> n) as u32
    } else {
        ((v as i32) >> 31) as u32
    }
}

/// The C's lsl32 helper: logical shift with the count
/// masked to a byte, shifting to zero past 31.
#[inline(always)]
fn lsl32(v: u32, n: u32) -> u32 {
    let n = n & 0xFF;
    if n == 0 {
        v
    } else if n < 32 {
        v << n
    } else {
        0
    }
}

#[no_mangle]
pub extern "C" fn fn_081dc5ec(bit_index: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    // FFI calls: each is its own scoped block.
    let stage_one = unsafe { ext_081dbae0(bit_index, fwd1, fwd2, fwd3) };
    let stage_two = unsafe { ext_081dc5d8(stage_one, fwd1, fwd2, fwd3) };
    let parity_word = asr32(stage_two, bit_index);
    let table_base = read_u32(TABLE_BASE_CELL);
    let selected = if (parity_word & 1) != 0 {
        read_u32(table_base.wrapping_add(WORD_OFF_172))
    } else {
        read_u32(table_base.wrapping_add(WORD_OFF_128))
    };
    let nibble = (selected >> 16) & 0xF;
    // FFI call in its own scoped block.
    unsafe { ext_08309260(0x08338DBC, 0x0600F801, 2, bit_index) };
    let bit = lsl32(1, bit_index);
    if (bit & nibble) != 0 {
        1
    } else {
        0
    }
}
