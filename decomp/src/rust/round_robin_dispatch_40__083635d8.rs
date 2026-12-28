//! S865 stock function at 0x083635d8 — Rust port (Task IR5)
//! of the Task IJ readability rewrite in
//! `src/app/0836/round_robin_dispatch_40__083635d8.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: full — a round-robin dispatch over the
//! 27-byte records at 0x142460A8: the index byte at
//! 0x04025C28 selects the record, the four entry arguments
//! are passed by pointer in a local array, and after the
//! call the index is re-read and advanced (39 wraps to 0,
//! any other value increments modulo 256).

#![no_std]

extern "C" {
    fn ext_08342ba0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Record table base.
const TABLE: u32 = 0x142460A8;
/// Round-robin index cell.
const CELL: u32 = 0x04025B98 + 0x1030;
/// Record size, also handed to the callee.
const RECORD_SIZE: u32 = 27;

/// Volatile byte read at the fixed index cell.
#[inline(always)]
fn read_cell() -> u8 {
    unsafe { core::ptr::read_volatile(CELL as *const u8) }
}

/// Volatile byte store at the fixed index cell.
#[inline(always)]
fn write_cell(value: u8) {
    unsafe { core::ptr::write_volatile(CELL as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn round_robin_dispatch_40__083635d8(fwd0: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    // The argument array is plain Rust; its address is
    // handed to the callee, exactly as the C's local array.
    let args: [u32; 4] = [fwd0, fwd1, fwd2, fwd3];
    let idx = read_cell() as u32;
    let ret = unsafe {
        ext_08342ba0(
            TABLE.wrapping_add(idx.wrapping_mul(RECORD_SIZE)),
            args.as_ptr() as u32,
            RECORD_SIZE,
            TABLE,
        )
    };
    let cur = read_cell() as u32;
    write_cell(if cur == 39 { 0 } else { cur.wrapping_add(1) & 0xFF } as u8);
    ret
}
