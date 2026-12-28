//! S865 stock function at 0x08233574 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the readability rewrite in
//! `src/app/0823/app_fn_08233574.c`.
//!
//! What it does (traced from the body): the global word
//! at 0x14235540 gates the sequence — zero returns 0.
//! The word is passed (reloaded before each use, as the
//! C performs it) to the open helper with the forwarded
//! arguments; a zero result returns 0. Two close-helper
//! calls follow (kinds 3 and 5), the global is cleared,
//! and the second call's result is returned.

#![no_std]

extern "C" {
    fn ext_08309850(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a080(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08233574(_unused0: u32, ctx1: u32, ctx2: u32, ctx3: u32) -> u32 {
    const GLOBAL: u32 = 0x14235540;
    // The global is reloaded before each use, as the C
    // performs it; FFI calls are the unsafe boundary.
    unsafe {
        let global = core::ptr::read_volatile(GLOBAL as *const u32);
        if global == 0 {
            return 0;
        }
        if ext_0830a080(global, ctx1, ctx2, ctx3) == 0 {
            return 0;
        }
        ext_08309850(core::ptr::read_volatile(GLOBAL as *const u32), 3, 0, 0);
        let result = ext_08309850(core::ptr::read_volatile(GLOBAL as *const u32), 5, 0, 0);
        core::ptr::write_volatile(GLOBAL as *mut u32, 0);
        result
    }
}
