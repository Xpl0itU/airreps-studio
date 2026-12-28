//! S865 stock function at 0x082f7d78 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/082f/app_fn_082f7d78.c`.
//!
//! What it does (traced from the body): zeroes the first
//! 1024 bytes of its 2048-byte frame and passes the buffer
//! at frame + 1004 to three callees in sequence — a setup
//! call, a fill call carrying the first argument, and a
//! check call with tag 0xE1E5. If the check returns
//! nonzero, that value is forwarded to a fourth callee and
//! its result returned; otherwise the check's zero is
//! returned. Arguments 1 and 2 are unused; the fourth is
//! the context forwarded to every callee.

#![no_std]

extern "C" {
    fn ext_082357e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08235958(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082f7d78(value: u32, _unused1: u32, _unused2: u32, ctx: u32) -> u32 {
    // The C's 2048-byte frame; the buffer at frame + 1004
    // is passed to three callees.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    // Volatile zeroing of the frame's first 1024 bytes,
    // the chain's frame model: the unsafe boundary.
    unsafe {
        let mut zp = frame_ptr;
        while zp < frame_ptr.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let buf = (frame_ptr as u32).wrapping_add(1004);
    // FFI calls on the frame buffer: the unsafe boundary,
    // as in the C.
    let check = unsafe {
        ext_082665c0(buf, 0, 9, ctx);
        ext_08309de0(buf, value, 8, ctx);
        ext_082357e8(0xE1E5, buf, 9, ctx)
    };
    if check != 0 {
        // FFI forwarding call: the unsafe boundary.
        return unsafe { ext_08235958(0, 0x060984FA, 1, check) };
    }
    check
}
