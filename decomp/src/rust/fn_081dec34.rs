//! S865 stock function at 0x081dec34 — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/081d/app_fn_081dec34.c`. Written to the Task
//! IX idiom standard v2: the retained frame is a
//! `MaybeUninit` buffer zeroed by an explicit volatile
//! loop in one scoped block, the three table words are
//! staged and the selected one reloaded through the
//! shared JD frame helpers (the C's selection address
//! frame +1000 + 0x10 + (a0 << 2) − 12 is frame +1004 +
//! (a0 << 2); only a0 of 0, 1 or 2 reaches it, the
//! other nonzero values having returned), the
//! destination word is written through the shared JD
//! volatile helper, control flow in safe code, no FFI
//! calls. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR8
//! / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced
//! (three words from the constant table at 0x0830A4D8
//! are staged in the frame; the first argument selects
//! both the staged word and the destination cell among
//! 0xA2080050/54/58, and the destination receives the
//! second argument's low halfword under the staged word
//! shifted up; the first table word is returned on
//! every path), but the table's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_frame_word, read_word, write_frame_word, write_word};

const TBL: u32 = 0x0830A4D8;

#[no_mangle]
pub extern "C" fn fn_081dec34(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude. The frame address never
    // escapes.
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let w0 = read_word(TBL);
    let w1 = read_word(TBL + 4);
    let w2 = read_word(TBL + 8);
    write_frame_word(frame, 1004, w0);
    write_frame_word(frame, 1008, w1);
    write_frame_word(frame, 1012, w2);
    let dst = if a0 == 1 {
        0xA2080054
    } else if a0 == 2 {
        0xA2080058
    } else if a0 != 0 {
        return w0;
    } else {
        0xA2080050
    };
    let sel = read_frame_word(frame, 1004 + ((a0 << 2) as usize));
    write_word(dst, (a1 & 0xFFFF) | (sel << 16));
    w0
}
