//! S865 stock function at 0x0823ba54 — Rust port (Task IR),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/0823/app_fn_0823ba54.c`.
//!
//! What it does (traced from the body): initialises a
//! context record at frame + 920 of its 2048-byte frame
//! (first 1024 bytes zeroed): after a setup callee, the
//! first two context words are cleared and four state
//! words are built by the render's stepwise arithmetic
//! (starting from 0x67452301) and stored at +928..+940.
//! A main callee then runs on the context with the final
//! state word; if it returns zero, a fallback callee runs
//! with the third argument instead of the first. A final
//! callee receives the context, the argument of whichever
//! middle call ran, and the state word, and the main (or
//! fallback) result is returned.

#![no_std]

extern "C" {
    fn ext_0823b1b4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823b1bc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823b92c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823b9a6(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0823ba54(word0: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    // The C's _frame[2048] stack area, 4-aligned here by
    // construction ([u32; 512]); the first 1024 bytes are
    // zeroed with the same volatile loop the C uses, and
    // every slot access below is a raw-pointer access into
    // it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    // Volatile zeroing of the frame's first 1024 bytes,
    // the chain's frame model: the unsafe boundary.
    unsafe {
        let mut p = frame_ptr;
        while p < frame_ptr.add(1024) {
            core::ptr::write_volatile(p, 0);
            p = p.add(1);
        }
    }
    let ctx = frame_ptr.wrapping_add(920) as u32;
    // FFI setup call on the context: the unsafe boundary.
    // The chain binds each ext_ name to the stock callee.
    unsafe {
        ext_0823b1b4(ctx, word1, word2, word3);
    }
    // Volatile context stores in the frame, with the state
    // words built by the render's stepwise arithmetic: the
    // unsafe boundary.
    let state = unsafe {
        core::ptr::write_volatile(frame_ptr.add(920) as *mut u32, 0);
        core::ptr::write_volatile(frame_ptr.add(924) as *mut u32, 0);
        let mut state: u32 = 0x67452301;
        core::ptr::write_volatile(frame_ptr.add(928) as *mut u32, state);
        state = state.wrapping_add(0x88888888);
        core::ptr::write_volatile(frame_ptr.add(932) as *mut u32, state);
        state = state.wrapping_add(0xA9000000);
        state = state.wrapping_sub(0x0012C000);
        state = state.wrapping_sub(0x00000E8B);
        core::ptr::write_volatile(frame_ptr.add(936) as *mut u32, state);
        state = state.wrapping_sub(0x88888888);
        core::ptr::write_volatile(frame_ptr.add(940) as *mut u32, state);
        state
    };
    // FFI main call: the unsafe boundary.
    let mut result = unsafe { ext_0823b92c(ctx, word0, word1, state) };
    let mut last_arg = word0;
    if result == 0 {
        // FFI fallback call: the unsafe boundary.
        result = unsafe { ext_0823b9a6(ctx, word2, word1, state) };
        last_arg = word2;
    }
    // FFI final call: the unsafe boundary.
    unsafe {
        ext_0823b1bc(ctx, last_arg, word1, state);
    }
    result
}
