//! S865 stock function at 0x0823ba54 — Rust port (Task IR),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ3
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

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0823b1b4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823b1bc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823b92c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823b9a6(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Scoped volatile word store into the frame: one raw
// operation, mirroring the C's access.
#[inline(always)]
fn write_frame_word(frame: *mut u8, offset: usize, value: u32) {
    unsafe { core::ptr::write_volatile(frame.add(offset) as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_0823ba54(word0: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    // The C's _frame[2048] stack area, 4-aligned here by
    // construction ([u32; 512]).
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound raw
    // operation (the volatile byte loop the C uses; a
    // zeroed array literal is chain-refused).
    unsafe {
        let mut p = frame_ptr;
        while p < frame_ptr.add(1024) {
            core::ptr::write_volatile(p, 0);
            p = p.add(1);
        }
    }
    let ctx = (frame_ptr as u32).wrapping_add(920);
    unsafe { ext_0823b1b4(ctx, word1, word2, word3) };
    write_frame_word(frame_ptr, 920, 0);
    write_frame_word(frame_ptr, 924, 0);
    let mut state: u32 = 0x67452301;
    write_frame_word(frame_ptr, 928, state);
    state = state.wrapping_add(0x88888888);
    write_frame_word(frame_ptr, 932, state);
    state = state.wrapping_add(0xA9000000);
    state = state.wrapping_sub(0x0012C000);
    state = state.wrapping_sub(0x00000E8B);
    write_frame_word(frame_ptr, 936, state);
    state = state.wrapping_sub(0x88888888);
    write_frame_word(frame_ptr, 940, state);
    let mut result = unsafe { ext_0823b92c(ctx, word0, word1, state) };
    let mut last_arg = word0;
    if result == 0 {
        result = unsafe { ext_0823b9a6(ctx, word2, word1, state) };
        last_arg = word2;
    }
    unsafe { ext_0823b1bc(ctx, last_arg, word1, state) };
    result
}
