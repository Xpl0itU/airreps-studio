//! S865 stock function at 0x083635d8 — Rust port (Task IR5)
//! of the Task IJ readability rewrite in
//! `src/app/0836/round_robin_dispatch_40__083635d8.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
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

#[no_mangle]
pub extern "C" fn round_robin_dispatch_40__083635d8(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The argument array is plain Rust; its address is
    // handed to the callee, exactly as the C's local array.
    let args: [u32; 4] = [a0, a1, a2, a3];
    // FFI call and volatile accesses to the index cell:
    // the unsafe boundary (fixed address; the array's
    // address escapes to the callee).
    unsafe {
        let idx = core::ptr::read_volatile(CELL as *const u8) as u32;
        let ret = ext_08342ba0(
            TABLE.wrapping_add(idx.wrapping_mul(27)),
            args.as_ptr() as u32,
            27,
            TABLE,
        );
        let cur = core::ptr::read_volatile(CELL as *const u8) as u32;
        core::ptr::write_volatile(
            CELL as *mut u8,
            if cur == 39 { 0 } else { cur.wrapping_add(1) & 0xFF } as u8,
        );
        ret
    }
}
