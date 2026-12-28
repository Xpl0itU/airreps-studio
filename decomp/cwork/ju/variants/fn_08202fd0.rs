//! S865 stock function at 0x08202fd0 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ3 readability rewrite in
//! `src/app/0820/app_fn_08202fd0.c`.
//!
//! What it does (traced from the body): forwards all four
//! arguments to the first helper, then passes its result
//! and an 8-byte local buffer to the second helper (kind
//! 6); a non-zero second result returns 0, otherwise a
//! trace line is logged and the result is 1.

#![no_std]

extern "C" {
    fn ext_08221a30(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083056a8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08202fd0(ctx0: u32, ctx1: u32, ctx2: u32, ctx3: u32) -> u32 {
    // The C's 8-byte buffer, 4-aligned here ([u32; 2]);
    // its address is the second callee's argument.
    let mut fbuf = core::mem::MaybeUninit::<[u32; 2]>::uninit();
    let bp = fbuf.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        // Task JU size restatement: the 8-byte buffer is
        // zeroed as two words (the C's byte loop over the
        // same 8 bytes).
        core::ptr::write_volatile(fbuf.as_mut_ptr(), 0);
        core::ptr::write_volatile(fbuf.as_mut_ptr().add(1), 0);
        let first = ext_08221a30(ctx0, ctx1, ctx2, ctx3);
        let second = ext_083056a8(first, bp as u32, 6, ctx3);
        if second != 0 {
            return 0;
        }
        ext_08309260(0x08338C50, 0x06062969, second, ctx3);
        1
    }
}
