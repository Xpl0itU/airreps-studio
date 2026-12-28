//! S865 stock function at 0x081ce5f4 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/081c/app_fn_081ce5f4.c`.
//!
//! What it does (traced from the body): builds the two-word
//! record (0, 4) at frame + 1000 of its 2048-byte frame
//! (first 1024 bytes zeroed) and passes it to a first
//! callee with tag 0x2045. If that call fails (nonzero), a
//! reporting callee runs and the function returns 0.
//! Otherwise it merges the first argument's low nine bits
//! into the record as an unaligned halfword at
//! frame + 1001, reloads the record's second word from
//! frame + 1004 (the 4 it stored, not an entry argument),
//! and returns a second callee's result on the record.
//! Arguments 1..3 are unused.

#![no_std]

extern "C" {
    fn ext_081e63e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e640c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ce5f4(value: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame; the two-word record at
    // frame + 1000 is passed to two callees.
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
    let rec = (frame_ptr as u32).wrapping_add(1000);
    // Volatile record stores in the frame: the unsafe
    // boundary.
    unsafe {
        core::ptr::write_volatile(frame_ptr.add(1000) as *mut u32, 0);
        core::ptr::write_volatile(frame_ptr.add(1004) as *mut u32, 4);
    }
    // FFI call on the frame record: the unsafe boundary.
    // The chain binds each ext_ name to the stock callee.
    let first = unsafe { ext_081e63e0(0x2045, rec, rec.wrapping_add(4), 4) };
    if first != 0 {
        // FFI reporting call: the unsafe boundary.
        unsafe {
            ext_08309260(0x08339318, 0x06002837, 0, 4);
        }
        return 0;
    }
    // Volatile merge of the value's low nine bits into the
    // record (the halfword store at frame + 1001 is
    // unaligned in the C) and reload of the record's
    // second word: the unsafe boundary.
    let second_word = unsafe {
        core::ptr::write_unaligned(frame_ptr.add(1001) as *mut u16, (value & 0x1FF) as u16);
        core::ptr::read_volatile(frame_ptr.add(1004) as *const u32)
    };
    // FFI tail call on the frame record: the unsafe
    // boundary.
    unsafe { ext_081e640c(0x2045, rec, second_word, 4) }
}
