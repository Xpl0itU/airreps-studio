//! S865 stock function at 0x082a1484 — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/082a/app_fn_082a1484.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — resolves a
//! record exactly as lookup_with_fallbacks__082a13e4
//! does (header halfword, key byte at record end - 3,
//! lookup callee), then dispatches on the byte at
//! the resolved record + 5: value 1 goes to the
//! submit callee with tag 0x44, anything else to the
//! fallback callee with the entry arguments. Returns
//! zero on both paths.

#![no_std]

extern "C" {
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0d90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn resolve_and_dispatch__082a1484(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses over the
    // caller-supplied record: the unsafe boundary
    // (raw addresses of unprovable extent).
    unsafe {
        let header = core::ptr::read_volatile(a0 as *const u16) as u32;
        let end = a0.wrapping_add(header);
        let key = core::ptr::read_volatile((end as *const u8).sub(3)) as u32;
        let found = ext_082d0ab0(key, a1, a2, end);
        let flag = core::ptr::read_volatile((found as *const u8).add(5)) as u32;
        if flag == 1 {
            ext_082d0d90(found, 0x44, a0, flag);
        } else {
            ext_08309150(a0, a1, a2, flag);
        }
        0
    }
}
