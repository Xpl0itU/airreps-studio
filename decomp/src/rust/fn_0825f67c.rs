//! S865 stock function at 0x0825f67c — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/0825/app_fn_0825f67c.c`. Written to the Task
//! IX idiom standard v2: the retained frame is a
//! `MaybeUninit` buffer zeroed by an explicit volatile
//! loop in one scoped block, the record built at frame
//! +920 is stored through the shared JD frame helpers
//! in the C's order (the two-chunk copy from 0x08317FCA
//! into frame +968 is a word loop over frame offsets,
//! and the loop-exit source pointer value is passed to
//! the third callee exactly as the C passes it), each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR8
//! / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! descriptor record is assembled at frame +920 from
//! constants, a copied 16-byte block and three bytes of
//! the fixed block at 0x14208183, then handed to two
//! callees), but the record's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_frame_byte, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc5bc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const COPY_SRC: u32 = 0x08317FCA;
const FIXED: u32 = 0x14208183;

#[no_mangle]
pub extern "C" fn fn_0825f67c(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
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
    write_frame_word(frame, 944, 0);
    write_frame_word(frame, 948, 0);
    write_frame_word(frame, 952, 0);
    write_frame_word(frame, 956, 0);
    let mut src = COPY_SRC;
    let mut dst_off = 968usize;
    let dst0 = fbase + 968;
    loop {
        let w0 = read_word(src);
        let w1 = read_word(src + 4);
        write_frame_word(frame, dst_off, w0);
        write_frame_word(frame, dst_off + 4, w1);
        dst_off += 8;
        src += 8;
        if src == COPY_SRC + 0x10 {
            break;
        }
    }
    write_frame_word(frame, 976, 0);
    unsafe { ext_082665c0(fbase + 920 + 0x3C, 0, 0x1C, src) };
    write_frame_byte(frame, 945, read_byte(FIXED + 16) as u8);
    write_frame_byte(frame, 946, read_byte(FIXED + 17) as u8);
    write_frame_byte(frame, 947, read_byte(FIXED + 18) as u8);
    write_frame_word(frame, 936, dst0);
    write_frame_word(frame, 928, fbase + 920 + 0x18);
    write_frame_word(frame, 932, 0x10);
    let f38 = fbase + 920 + 0x38;
    write_frame_word(frame, 924, 0x20);
    write_frame_word(frame, 940, 0x10);
    write_frame_word(frame, 920, f38);
    unsafe { ext_081fc5bc(fbase + 920, fbase + 920 + 8, fbase + 920 + 0x10, 0x20) };
    unsafe { ext_08309de0(FIXED + 0xF, f38, 0x10, 0x20) }
}
