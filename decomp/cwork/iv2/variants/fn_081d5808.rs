//! S865 stock function at 0x081d5808 — Rust port (Task IR4),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/081d/app_fn_081d5808.c`.
//!
//! What it does (traced from the body): a first callee
//! fills the five-byte buffer at frame + 1008 of its
//! 2048-byte frame (first 1024 bytes zeroed); any result
//! other than 1 is returned at once. If the fixed byte at
//! 0x14209954 is at least 2, the buffer byte at +1012
//! shifted right by 2 goes to a field callee (tag 0x102).
//! The byte at +1012 is then masked to its low two bits,
//! stored back, and reported (tag 0x106); the byte at
//! +1010 is reported too (tag 0x116) and that call's result
//! is returned. Only the fourth argument is used, as the
//! first callee's context.

#![no_std]

extern "C" {
    fn ext_081d1588(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4da8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081d5808(_unused0: u32, _unused1: u32, _unused2: u32, ctx: u32) -> u32 {
    // The C's 2048-byte frame; the first callee fills the
    // five-byte buffer at frame + 1008 and the code then
    // reads and rewrites its bytes at +1012 and +1010, so
    // the zeroing prelude stays.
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
    let frame_addr = frame_ptr as u32;
    // FFI fill call on the frame buffer: the unsafe
    // boundary. The chain binds each ext_ name to the stock
    // callee.
    let fill = unsafe { ext_081d4da8(0x11D, frame_addr.wrapping_add(1008), 5, ctx) };
    if fill != 1 {
        return fill;
    }
    // Volatile read of the fixed count byte: the unsafe
    // boundary.
    let count = unsafe { core::ptr::read_volatile(0x14209954 as *const u8) } as u32;
    if count >= 2 {
        // Volatile read of the buffer byte and the field
        // call: the unsafe boundary.
        unsafe {
            let byte = core::ptr::read_volatile(frame_ptr.add(1012)) as u32;
            ext_081d1588(0x102, 0x3F, 5, byte >> 2);
        }
    }
    // Volatile mask-and-store of the buffer byte and its
    // report call: the unsafe boundary.
    unsafe {
        let masked = (core::ptr::read_volatile(frame_ptr.add(1012)) as u32) & 3;
        core::ptr::write_volatile(frame_ptr.add(1012), masked as u8);
        ext_081d1588(0x106, 3, 1, masked);
    }
    // Volatile read of the second buffer byte and the
    // final report call: the unsafe boundary.
    unsafe {
        let byte2 = core::ptr::read_volatile(frame_ptr.add(1010)) as u32;
        ext_081d1588(0x116, 3, 1, byte2)
    }
}
