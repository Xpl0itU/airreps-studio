//! S865 stock function at 0x0833bed8 — Rust port (Task IR4),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/0833/app_fn_0833bed8.c`.
//!
//! What it does (traced from the body): reads the state
//! byte at +28 of the object pointed to by the word at
//! 0x14240554; if it is 1, the first argument is returned
//! at once. Otherwise a first callee runs (with the state
//! byte), and a reporting callee runs if its result is
//! below 0x4B8. It then builds a record in its 2048-byte
//! frame (first 1024 bytes zeroed) from the stack-passed
//! words above frame + 1024 — the word at +1028 is copied
//! to +992, the word at +1024 and a self reference
//! (frame + 1018) are stored at +988/+984, the self
//! reference again at +1004 — and returns a final callee's
//! result carrying the word at frame + 1032. Frame reads
//! and stores are transcribed verbatim rather than
//! modelled, as in the C.

#![no_std]

extern "C" {
    fn ext_0833fe90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833ff10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08340170(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0833bed8(word0: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    // The C's 2048-byte frame; the render reads its
    // stack-passed arguments from frame + 1024 and above
    // and builds a record below that line — every read
    // and store transcribed verbatim rather than modelled.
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
    // Volatile reads of the fixed object pointer and its
    // state byte: the unsafe boundary.
    let state_byte = unsafe {
        let obj = core::ptr::read_volatile(0x14240554 as *const u32);
        core::ptr::read_volatile((obj as *mut u8).add(28)) as u32
    };
    if state_byte == 1 {
        return word0;
    }
    // FFI first call and the conditional reporting call:
    // the unsafe boundary. The chain binds each ext_ name
    // to the stock callee.
    unsafe {
        let first = ext_0833ff10(word0, word1, word2, state_byte);
        if first < 0x4B8 {
            ext_0833fe90(0x08329C3E, 0x08329B92, 0x7A6, state_byte);
        }
    }
    // Volatile record construction in the frame from the
    // stack-passed words, in the C's order: the unsafe
    // boundary.
    unsafe {
        let stack_word = core::ptr::read_volatile(frame_ptr.add(1028) as *const u32);
        core::ptr::write_volatile(frame_ptr.add(992) as *mut u32, stack_word);
        let head_word = core::ptr::read_volatile(frame_ptr.add(1024) as *const u32);
        let self_ref = frame_addr.wrapping_add(984).wrapping_add(0x34);
        core::ptr::write_volatile(frame_ptr.add(984) as *mut u32, self_ref);
        core::ptr::write_volatile(frame_ptr.add(988) as *mut u32, head_word);
        core::ptr::write_volatile(frame_ptr.add(1004) as *mut u32, self_ref);
    }
    // Volatile read of the stack-passed tail word and the
    // final call: the unsafe boundary.
    unsafe {
        let tail_word = core::ptr::read_volatile(frame_ptr.add(1032) as *const u32);
        ext_08340170(word0, word1, word3, tail_word)
    }
}
