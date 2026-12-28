//! S865 stock function at 0x0823d668 — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/0823/app_fn_0823d668.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).
//!
//! Name evidence: the body scans the six-entry table at
//! 0x14207690 (stride 0x2C) for a word equal to its
//! second argument and returns the entry index, or logs
//! and returns 0xFF when no entry matches.

#![no_std]

extern "C" {
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn find_table_index__0823d668(_a0: u32, key: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile table reads: the unsafe
    // boundary, mirroring the C's access mix.
    unsafe {
        let mut i: u32 = 0;
        loop {
            if i == 6 {
                break;
            }
            let w = core::ptr::read_volatile(
                0x14207690u32.wrapping_add(0x2C * i) as *const u32,
            );
            if w == key {
                return i & 0xFF;
            }
            i += 1;
        }
        ext_08309260(0x0833928C, 0x0609E8B0, 3, key);
        ext_08267e20(0x0609E8FC + 0x4A, 0x0609E8FC, 0x134, key);
        0xFF
    }
}
