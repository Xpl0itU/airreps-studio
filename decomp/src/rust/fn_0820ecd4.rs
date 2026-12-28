//! S865 stock function at 0x0820ecd4 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ3 readability rewrite in
//! `src/app/0820/app_fn_0820ecd4.c`.
//!
//! What it does (traced from the body): a null `record`
//! first goes to the diagnostic helper (execution
//! continues regardless, as in the C); the trace helper
//! logs the record, `byte_value` is stored at record +
//! 12, and the trace result is returned.

#![no_std]

extern "C" {
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0820ecd4(record: u32, byte_value: u32, _unused2: u32, ctx: u32) -> u32 {
    // FFI calls and the volatile store: the unsafe
    // boundary. The null path still falls through to the
    // log call and the store, as in the C.
    unsafe {
        if record == 0 {
            ext_08267e20(0x06072A47 + 0x4D, 0x06072A47, 0x112, ctx);
        }
        let logged = ext_08309260(0x08339484, 0x06072A9B, 2, record);
        core::ptr::write_volatile(record.wrapping_add(12) as *mut u8, byte_value as u8);
        logged
    }
}
