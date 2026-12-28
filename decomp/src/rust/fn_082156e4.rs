//! S865 stock function at 0x082156e4 — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/0821/app_fn_082156e4.c`. Written to the Task
//! IX idiom standard v2: the retained frame is a
//! `MaybeUninit` buffer zeroed by an explicit volatile
//! loop in one scoped block (its address never escapes;
//! the tail's word stores into it go through the shared
//! JD frame helper, in the C's order), all other memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. The fourth lookup's path-dependent
//! argument pair is tracked in v1/v2 exactly as the C
//! rewrite tracks it. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR8 / adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced
//! (three keyed lookups in sequence until one returns a
//! node; on the third key's miss path a record is
//! built and linked through the node's +24 slot, the
//! node's fields are then filled from the self record,
//! and a byte scatter of the field8 record's first six
//! bytes lands in the frame tail before the log call),
//! but the structures' meaning is not established, so
//! the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_byte, write_frame_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08215684(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08216f7c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082186b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08218ca0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828daa4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082156e4(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude. The frame address never
    // escapes; only the tail scatter writes it.
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let self_rec = a0;
    let mut v = unsafe { ext_082186b8(0x00000003, read_word(self_rec + 8), a2, a3) };
    let mut keep = v;
    let field8 = read_word(self_rec + 8);
    if v == 0 {
        v = unsafe { ext_082186b8(0x00000002, field8, a2, a3) };
        keep = v;
    }
    if v == 0 {
        v = unsafe { ext_082186b8(0x00000005, 0, a2, a3) };
        keep = v;
        let mut v1 = 0u32;
        let mut v2 = a2;
        let mut prev = v;
        if v == 0 {
            prev = unsafe { ext_08267e20(0x06078AAE + 0x00000046, 0x06078AAE, 0x000002CC, a3) };
            v1 = 0x06078AAE;
            v2 = 0x000002CC;
        }
        let s = unsafe { ext_08215684(prev, v1, v2, a3) };
        write_word(keep + 24, s);
        write_byte(s + 8, 0);
        let t = unsafe { ext_08218ca0(read_word(self_rec + 8), v1, v2, 0) };
        let node = read_word(keep + 24);
        write_word(node + 24, t);
        write_word(node + 28, v1);
        write_byte(read_word(keep + 24) + 18, 0x00000002);
    }
    write_word(keep + 96, read_word(self_rec));
    write_byte(keep + 100, read_byte(self_rec + 4) as u8);
    unsafe {
        ext_08309de0(
            keep + 4,
            read_word(self_rec + 8),
            0x00000006,
            read_byte(self_rec + 4),
        )
    };
    let u = unsafe {
        ext_0828daa4(
            read_word(self_rec),
            0x00000001,
            0x00000006,
            read_byte(self_rec + 4),
        )
    };
    unsafe { ext_08216f7c(keep, 0x3C001200, self_rec, read_byte(self_rec + 4)) };
    write_frame_word(frame, 992, read_byte(field8 + 5));
    write_frame_word(frame, 988, read_byte(field8 + 4));
    write_frame_word(frame, 984, read_byte(field8 + 3));
    write_frame_word(frame, 980, read_byte(field8 + 2));
    write_frame_word(frame, 976, read_byte(field8 + 1));
    let b0 = read_byte(field8);
    write_frame_word(frame, 968, keep);
    write_frame_word(frame, 972, b0);
    unsafe { ext_08309260(0x08339484, 0x06078B12, 0x00000008, read_word(keep + 96)) };
    u
}
