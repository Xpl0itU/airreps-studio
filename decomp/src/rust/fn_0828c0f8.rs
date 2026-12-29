//! S865 stock function at 0x0828c0f8 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828c0f8.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — HFP connection setup as rendered, register-faithful: a zero second argument first reports through 0x081FC7FC; mode 0x40 reuses an existing registration (0x08285900) or reports its absence, clears the channel's +88 byte and queues it through 0x08287984 with a stack struct holding just the channel; modes 0x10/0x20 allocate a channel (0x0828BC80; a null allocation logs and returns 0), copy the descriptor fields from the third argument into the channel, queue the name through 0x08283798, log the copied fields, run 0x081FD824/0x082752D4/0x08276B14, store a non-zero handle at +80, and queue through 0x08287984 with a stack struct of channel, second argument, the constant 0x08289FF5 and third argument; any other mode logs, reports through 0x081FC7FC and returns 0. The stack struct's words are written before each use exactly as the render writes them (zero elsewhere on the first use, from the render's frame zeroing).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, write_byte, write_frame_word, write_halfword};

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fd824(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082752d4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08276b14(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08285900(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08287984(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828bc80(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828c0f8(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The render's stack struct (four words at the
    // callee-facing base): every word is written before
    // each use, zeroes first per the render's frame
    // zeroing. MaybeUninit + explicit writes per v2.
    let mut frame = core::mem::MaybeUninit::<[u8; 16]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    if a1 == 0 {
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_081fc7fc(a1, 0x060E21B7 + 0x52, 0x060E21B7, 0x78) };
    }
    // SAFETY: FFI call to the chain-bound callee.
    let logged = unsafe { ext_081fc2e4(0x0832D44F, 0x060303AB, 1, a0) };
    if a0 == 0x40 {
        // SAFETY: FFI call to the chain-bound callee.
        let chan = unsafe { ext_08285900(a1, 0x08289FF5, 1, a0) };
        if chan == 0 {
            // SAFETY: FFI call to the chain-bound callee.
            unsafe { ext_081fc7fc(chan, 0x060E2224 + 0x52, 0x060E2224, 0x7C) };
        }
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_081fc2e4(0x0832D44F, 0x06030376, 1, chan) };
        write_byte(chan + 88, 0);
        write_frame_word(frame_ptr, 0, chan);
        write_frame_word(frame_ptr, 4, 0);
        write_frame_word(frame_ptr, 8, 0);
        write_frame_word(frame_ptr, 12, 0);
        let frame_arg = frame_ptr as u32;
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_08287984(0x40, frame_arg, 1, 0) };
        return chan;
    }
    if a0 == 0x10 || a0 == 0x20 {
        // SAFETY: FFI call to the chain-bound callee; the
        // render passes the log result as the first
        // argument, exactly as here.
        let chan = unsafe { ext_0828bc80(logged, 0x060303AB, 1, a0) };
        if chan == 0 {
            // SAFETY: FFI call to the chain-bound callee.
            unsafe { ext_081fc2e4(0x0832D44F, 0x0603027E, chan, a0) };
            return chan;
        }
        if a2 == 0 {
            // SAFETY: FFI call to the chain-bound callee.
            unsafe { ext_081fc7fc(a2, 0x060E229C + 0x52, 0x060E229C, 0x87) };
        }
        write_halfword(chan + 84, read_halfword_wide(a2 + 7) as u16);
        write_byte(chan + 89, read_byte(a2 + 12) as u8);
        write_halfword(chan + 86, read_halfword_wide(a2 + 9) as u16);
        write_byte(chan + 90, read_byte(a2 + 13) as u8);
        write_byte(chan + 88, read_byte(a2 + 11) as u8);
        let last = read_byte(a2 + 13);
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_08283798(chan + 0x5B, a2 + 0xE, 9, last) };
        let field84 = read_halfword_wide(chan + 84);
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_081fc2e4(0x0832D44F, 0x06030300, 6, field84) };
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_081fd824(chan + 0x46, 0x06030300, 6, field84) };
        // SAFETY: FFI call to the chain-bound callee.
        let step = unsafe { ext_082752d4(a1, 0x06030300, 6, field84) };
        // SAFETY: FFI call to the chain-bound callee.
        let handle = unsafe { ext_08276b14(step, 0x06030300, 6, field84) };
        if handle != 0 {
            write_halfword(chan + 80, handle as u16);
        }
        let field80 = read_halfword_wide(chan + 80);
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_081fc2e4(0x0832D44F, 0x060302CC, 1, field80) };
        write_frame_word(frame_ptr, 0, chan);
        write_frame_word(frame_ptr, 4, a1);
        write_frame_word(frame_ptr, 8, 0x08289FF5);
        write_frame_word(frame_ptr, 12, a2);
        let frame_arg = frame_ptr as u32;
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_08287984(a0, frame_arg, 1, field80) };
        return chan;
    }
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc2e4(0x0832D44F, 0x0603024A, 1, a0) };
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc7fc(0, 0x060E2303 + 0x52, 0x060E2303, 0xA5) };
    0
}
