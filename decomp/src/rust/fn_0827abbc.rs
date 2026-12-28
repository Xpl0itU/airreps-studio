//! S865 stock function at 0x0827abbc — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/0827/app_fn_0827abbc.c`. Written to the Task
//! IX idiom standard v2: the retained frame is a
//! `MaybeUninit` buffer zeroed by an explicit volatile
//! loop in one scoped block, the record at frame +1000
//! is built through the shared JD frame helpers, all
//! other access through the shared JD volatile
//! helpers, each FFI call in its own unsafe block,
//! control flow in safe code. (On a null first argument
//! the log call runs and the body continues into the
//! +12 read, exactly as the C rewrite leaves it.)
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! counter byte at the object's +30 is incremented and
//! mirrored into the frame record and the argument's
//! +31; the record carries the second argument at
//! +1004 and the counter at +1001, and the reloaded
//! object pointer and the record go to the final
//! callee), but the record's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    read_byte, read_word, write_byte, write_frame_byte, write_frame_halfword, write_frame_word,
};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827aa78(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0827abbc(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude. The frame address escapes
    // only as an integer FFI argument.
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    if a0 == 0 {
        unsafe { ext_081fc7fc(0, 0x060DA588 + 0x4A, 0x060DA588, 0x308) };
    }
    let obj = read_word(a0 + 12);
    write_frame_halfword(frame, 1002, a2 as u16);
    write_frame_byte(frame, 1000, 4);
    let cnt = read_byte(obj + 30);
    let cnt2 = (cnt + 1) & 0xFF;
    write_byte(obj + 30, cnt2 as u8);
    write_frame_word(frame, 1004, a1);
    let obj2 = read_word(a0 + 12);
    write_byte(a0 + 31, cnt2 as u8);
    write_frame_byte(frame, 1001, cnt2 as u8);
    unsafe { ext_0827aa78(obj2, frame as u32 + 1000, 0x0827C7E9, cnt2) }
}
