//! S865 stock function at 0x081cc65c — Rust port (Task
//! NV-B) of the C source of record in
//! `decomp/src/app/081c/app_fn_081cc65c.c`. Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NVB).
//!
//! Understanding: partial — one-time init (when the word at 0x142090F4 is zero: ext_0830a150, ext_081cc4e8 with (0x11, 0x0400087D), set the flag word to 1), then rejects (returns ~1) when a0 exceeds 0x1C or a1 is zero; otherwise registers through ext_08309fb0/ext_0830a390, clears the pair at 0x142090F8 + (a0<<3), combines the results of ext_081cc568 (arg: byte at a1) and ext_081cc5f4 (arg: word at a1+4), runs ext_0830a150 and ext_083099e0, and returns the combined result sign-extended from a byte. The frame address escapes to ext_08309fb0, so the frame is materialised exactly as in the C.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsl, read_byte, read_frame_word, read_word, write_frame_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cc4e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cc568(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cc5f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083099e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309fb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a150(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a390(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const FLAG_WORD: u32 = 0x142090F4;
const PAIR_BASE: u32 = 0x142090F8;

#[no_mangle]
pub extern "C" fn fn_081cc65c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte local frame, its first 1024
    // bytes zeroed by the chain-honest volatile loop.
    let mut frame = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    write_frame_word(bp, 1000, a0);
    write_frame_word(bp, 1004, a1);
    write_frame_word(bp, 1008, 0);
    write_frame_word(bp, 1012, 0);
    write_frame_word(bp, 1016, 0);
    write_frame_word(bp, 1020, 0);
    let flag = read_word(FLAG_WORD);
    let mut r3 = flag;
    if flag == 0 {
        unsafe { ext_0830a150(a0, a1, a2, flag) };
        unsafe { ext_081cc4e8(0x11, 0x0400087D, a2, flag) };
        r3 = 1;
        write_word(FLAG_WORD, 1);
    }
    if a0 > 0x1C || a1 == 0 {
        return !1u32;
    }
    unsafe { ext_08309fb0((bp as u32) + 1004, a1, a2, r3) };
    let slot = read_frame_word(bp, 1004);
    write_word(PAIR_BASE + (a0 << 3), 0);
    let pair = PAIR_BASE.wrapping_add(arm_lsl(a0, 3));
    write_word(pair + 4, 0);
    unsafe { ext_0830a390(slot, a1, 0, pair) };
    let byte_arg = read_byte(a1);
    let first = unsafe { ext_081cc568(a0, byte_arg, 0, pair) };
    let word_arg = read_word(a1 + 4);
    let second = unsafe { ext_081cc5f4(a0, word_arg, 0, pair) };
    let combined = first | second;
    unsafe { ext_0830a150(a0, word_arg, 0, pair) };
    unsafe { ext_083099e0(a0, word_arg, 0, pair) };
    ((combined << 24) as i32 >> 24) as u32
}
