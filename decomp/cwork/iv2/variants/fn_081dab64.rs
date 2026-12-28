//! S865 stock function at 0x081dab64 — Rust port (Task IR4),
//! refactored under Task IV batch 2. Original: the Task IJ2
//! readability rewrite in `src/app/081d/app_fn_081dab64.c`.
//!
//! What it does (traced from the body): runs a first callee
//! with all four arguments and adds 0x64 to its result; if
//! that sum is zero it is returned at once. Otherwise two
//! reporting callees bracket a second callee run (again
//! with all four arguments), the fixed byte at 0x1420A385
//! is cleared, and the second callee's result is returned.

#![no_std]

extern "C" {
    fn ext_081da890(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081daa04(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083095a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083098a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081dab64(word0: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    // FFI first call: the unsafe boundary, as in the C.
    // The chain binds each ext_ name to the stock callee.
    let probe = unsafe { ext_081da890(word0, word1, word2, word3) }.wrapping_add(0x64);
    if probe == 0 {
        return probe;
    }
    // FFI reporting and second calls: the unsafe boundary.
    let second = unsafe {
        ext_083095a0(0x92, word1, word2, word3);
        ext_081daa04(word0, word1, word2, word3)
    };
    // FFI reporting call and the fixed byte clear: the
    // unsafe boundary.
    unsafe {
        ext_083098a0(0x92, word1, word2, word3);
        core::ptr::write_volatile(0x1420A385 as *mut u8, 0);
    }
    second
}
