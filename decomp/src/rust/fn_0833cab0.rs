//! S865 stock function at 0x0833cab0 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/0833/app_fn_0833cab0.c`.
//!
//! What it does (traced from the body): with a nonzero
//! first argument, it chains three callees whose argument
//! slots start as arguments 1..3. If the word at
//! 0x1420B254 is nonzero, a preliminary callee runs with
//! fixed tag arguments and the slots are replaced by those
//! tags and the word. The chain's last result is returned
//! if nonzero; otherwise — and on the null-argument path —
//! it writes 0x10000000 to the fixed register 0xE000ED04
//! and returns 0.

#![no_std]

extern "C" {
    fn ext_0833ba48(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833c460(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833c7e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083401c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0833cab0(handle: u32, slot1: u32, slot2: u32, slot3: u32) -> u32 {
    if handle != 0 {
        let mut slot1 = slot1;
        let mut slot2 = slot2;
        let mut slot3 = slot3;
        let mut result = handle;
        // Volatile read of the fixed state word: the unsafe
        // boundary, as in the C.
        let state = unsafe { core::ptr::read_volatile(0x1420B254 as *const u32) };
        if state != 0 {
            // FFI preliminary call: the unsafe boundary.
            // The chain binds each ext_ name to the stock
            // callee.
            result = unsafe { ext_083401c0(0x060148D7 + 0x3A, 0x060148D7, 0x517, state) };
            slot1 = 0x060148D7;
            slot2 = 0x517;
            slot3 = state;
        }
        // FFI callee chain: the unsafe boundary.
        result = unsafe {
            result = ext_0833c7e8(result, slot1, slot2, slot3);
            result = ext_0833c460(handle, 0, slot2, slot3);
            ext_0833ba48(result, 0, slot2, slot3)
        };
        if result != 0 {
            return result;
        }
    }
    // Volatile write to the fixed register: the unsafe
    // boundary.
    unsafe {
        core::ptr::write_volatile(0xE000ED04 as *mut u32, 0x10000000);
    }
    0
}
