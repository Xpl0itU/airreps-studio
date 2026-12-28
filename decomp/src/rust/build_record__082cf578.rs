//! S865 stock function at 0x082cf578 — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/082c/app_fn_082cf578.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).
//!
//! Name evidence: the body takes a fresh block from the
//! allocation callee and fills its fields (tag halfword
//! 0x1C, a 1 halfword, the two argument bytes and the
//! packed byte) before handing the block to the final
//! callee.

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309bb0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn build_record__082cf578(byte0: u32, byte1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile field stores into the fresh
    // block: the unsafe boundary, mirroring the C.
    unsafe {
        let p = ext_08309bb0(0x1D, 1, a2, a3);
        if p == 0 {
            return 0;
        }
        ext_082665c0(p, 0, 0x14, a3);
        let packed = a3 | (a2 << 1);
        core::ptr::write_volatile(p as *mut u16, 0x1C);
        core::ptr::write_volatile(p.wrapping_add(16) as *mut u16, 1);
        core::ptr::write_volatile(p.wrapping_add(26) as *mut u8, byte0 as u8);
        core::ptr::write_volatile(p.wrapping_add(27) as *mut u8, byte1 as u8);
        core::ptr::write_volatile(p.wrapping_add(0x1C) as *mut u8, packed as u8);
        ext_082d11a0(p, 1, packed, 0x1C);
        1
    }
}
