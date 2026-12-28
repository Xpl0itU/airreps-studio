//! S865 stock function at 0x082096c0 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ4 readability rewrite in
//! `src/app/0820/app_fn_082096c0.c`.
//!
//! What it does (traced from the body): logs a trace line,
//! then queries the lookup helper; a zero result returns
//! 0, otherwise a second trace line carrying the result
//! is logged and its result returned. Only `ctx` is used,
//! forwarded to both helpers.

#![no_std]

extern "C" {
    fn ext_08274d3c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082096c0(_unused0: u32, _unused1: u32, _unused2: u32, ctx: u32) -> u32 {
    // FFI calls are the unsafe boundary.
    unsafe {
        ext_08309260(0x08338CA4, 0x0606BA01, 0, ctx);
        let found = ext_08274d3c(0, 1, 0, ctx);
        if found == 0 {
            return 0;
        }
        ext_08309260(0x08338CA4, 0x0606BA49, 1, found)
    }
}
