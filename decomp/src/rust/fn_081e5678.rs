//! S865 stock function at 0x081e5678 — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/081e/app_fn_081e5678.c`. Written to the Task
//! IX idiom standard v2: the retained frame is a
//! `MaybeUninit` buffer zeroed by an explicit volatile
//! loop in one scoped block, the record at frame +992
//! is rewritten and read back through the shared JD
//! frame helpers, all other access through the shared
//! JD volatile helpers, each FFI call in its own unsafe
//! block, control flow in safe code. The branch on the
//! first result is its bit 1, transcribed in the
//! rewrite's own (x << 0x1E) sign-test form. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! two-step lookup produces an index; one of three
//! constant tables supplies the frame record's +1000
//! word and one of three string pointers its +992 word,
//! chosen by the first result's bit 1 and later by a
//! computed byte; two one-byte toggles at frame +1011
//! bracket the notify calls), but the record's meaning
//! is not established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    read_byte, read_frame_byte, read_word, write_byte, write_frame_byte, write_frame_halfword,
    write_frame_word,
};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081d0ee6(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d0eea(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081dd92c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ddb54(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ddb8c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e5560(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308db0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081e5678(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude. The frame address escapes
    // only as integer FFI arguments.
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let fbase = frame as u32;
    write_frame_halfword(frame, 1012, 0);
    let x = unsafe { ext_081d0ee6(a0, a1, a2, 0) };
    let y = unsafe { ext_081d0eea(x, a1, a2, 0) };
    write_frame_word(frame, 996, y);
    write_frame_word(frame, 1000, read_word(0x0830E8B8 + (y << 2)));
    write_frame_word(frame, 992, 0x0830E5DD);
    let s0 = unsafe { ext_08308db0(0x08339318, 0x0830E882, 0x00000181, 0x00000001) };
    if ((x << 0x1E) as i32) < 0 {
        let z = unsafe { ext_081dd92c(s0, 0x0830E882, 0x00000181, x << 0x1E) };
        write_frame_word(frame, 996, z);
        write_frame_word(frame, 1000, read_word(0x0830E990 + (z << 2)));
        write_frame_word(frame, 992, 0x0830E5FC);
        unsafe { ext_08308db0(0x08339318, 0x0830E882, 0x0000018E, 0x00000001) };
    } else {
        write_frame_word(frame, 996, x);
        write_frame_word(frame, 1000, read_word(0x0830E924 + (x << 2)));
        write_frame_word(frame, 992, 0x0830E61C);
        unsafe { ext_08308db0(0x08339318, 0x0830E882, 0x00000191, 0x00000001) };
    }
    let bit = read_byte(0x04024404 + 1) & 0x00000001;
    if bit == 0 {
        unsafe { ext_08309260(0x08339318, 0x0601A8B5, 0, 0x04024404) };
    }
    unsafe { ext_08309260(0x08339318, 0x0601A8F1, 0x00000001, read_word(0xE0101000)) };
    unsafe { ext_08309260(0x08339318, 0x0601A919, 0x00000001, read_word(0xE0101004)) };
    let t = read_word(0xA2240214);
    let s3 = unsafe { ext_08309260(0x08339318, 0x0601A941, 0x00000001, t) };
    let w = unsafe { ext_081e5560(s3, 0x0601A941, 0x00000001, t) };
    write_byte(0x14206EB0, w as u8);
    write_frame_word(frame, 996, read_word(0x0830E894 + (w << 2)));
    write_frame_word(frame, 992, 0x0830E63A);
    unsafe { ext_08308db0(0x08339318, 0x0830E882, 0x000001B1, 0x00000001) };
    unsafe { ext_081ddb8c(0, fbase + 992 + 0x00000014, 0x00000002, 0x00000001) };
    write_frame_byte(frame, 1011, 1);
    unsafe { ext_081ddb54(0, fbase + 992 + 0x00000013, 0x00000001, 0x00000001) };
    write_frame_byte(frame, 1011, 0);
    unsafe { ext_081ddb54(0x00000001, fbase + 992 + 0x00000013, 0x00000001, 0) };
    write_frame_word(frame, 992, read_frame_byte(frame, 1012));
    unsafe { ext_08309260(0x08339318, 0x0601A969, 0x00000002, read_frame_byte(frame, 1013)) }
}
