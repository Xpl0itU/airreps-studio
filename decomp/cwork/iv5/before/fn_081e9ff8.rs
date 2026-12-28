//! S865 stock function at 0x081e9ff8 — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/081e/app_fn_081e9ff8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: partial — the mechanics are fully
//! traced (logs; only the zero first argument with a
//! nonzero fourth proceeds: a callee derives a byte
//! that is published to the cell at 0x14230958, logged
//! again, and copied out through the third argument),
//! but the byte's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08221b84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Published byte cell.
const CELL: u32 = 0x14230958;

#[no_mangle]
pub extern "C" fn fn_081e9ff8(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses to the cell and
    // the out byte: the unsafe boundary.
    unsafe {
        let t = ext_08309260(0x083388D0, 0x0601E01A, 3, a0);
        if a0 != 0 {
            return 0;
        }
        if a3 == 0 {
            return 1;
        }
        let v = ext_08221b84(t, 0x0601E01A, 3, a0);
        core::ptr::write_volatile(CELL as *mut u8, v as u8);
        ext_08309260(0x083388D0, 0x0601E076, 1, v);
        let published = core::ptr::read_volatile(CELL as *const u8);
        core::ptr::write_volatile(a2 as *mut u8, published);
        1
    }
}
