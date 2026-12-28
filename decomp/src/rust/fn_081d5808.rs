//! S865 stock function at 0x081d5808 — Rust port (Task IR4),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ3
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

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081d1588(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4da8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Scoped volatile byte helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_byte_at(ptr: *mut u8, offset: usize) -> u32 {
    unsafe { core::ptr::read_volatile(ptr.add(offset)) as u32 }
}

#[inline(always)]
fn write_byte_at(ptr: *mut u8, offset: usize, value: u8) {
    unsafe { core::ptr::write_volatile(ptr.add(offset), value) }
}

#[inline(always)]
fn read_byte(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[no_mangle]
pub extern "C" fn fn_081d5808(_unused0: u32, _unused1: u32, _unused2: u32, ctx: u32) -> u32 {
    // The C's 2048-byte frame; the first callee fills the
    // five-byte buffer at frame + 1008 and the code then
    // reads and rewrites its bytes at +1012 and +1010, so
    // the zeroing prelude stays.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound raw
    // operation (the volatile byte loop the C uses; a
    // zeroed array literal is chain-refused).
    unsafe {
        let mut zp = frame_ptr;
        while zp < frame_ptr.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = frame_ptr as u32;
    let fill = unsafe { ext_081d4da8(0x11D, frame_addr.wrapping_add(1008), 5, ctx) };
    if fill != 1 {
        return fill;
    }
    if read_byte(0x14209954) >= 2 {
        let byte = read_byte_at(frame_ptr, 1012);
        unsafe { ext_081d1588(0x102, 0x3F, 5, byte >> 2) };
    }
    let masked = read_byte_at(frame_ptr, 1012) & 3;
    write_byte_at(frame_ptr, 1012, masked as u8);
    unsafe { ext_081d1588(0x106, 3, 1, masked) };
    let byte2 = read_byte_at(frame_ptr, 1010);
    unsafe { ext_081d1588(0x116, 3, 1, byte2) }
}
