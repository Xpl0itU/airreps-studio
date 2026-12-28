//! S865 stock function at 0x0823c6e2 — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/0823/app_fn_0823c6e2.c`. Written to the Task
//! IX idiom standard v2: the retained frame is a
//! `MaybeUninit` buffer zeroed by an explicit volatile
//! loop in one scoped block, the entry's a3 word is
//! stored and reloaded through the shared JD frame
//! helpers (read_frame_word is new in the shared module
//! with this port, under JD's discipline), the record
//! base at frame +892 is passed to every callee as an
//! integer, each FFI call in its own unsafe block,
//! control flow in safe code. The trailing calls'
//! path-dependent argument pair is tracked in v1/v2
//! exactly as the C rewrite tracks it. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! chain of lookups over the frame record, each zero
//! result advancing to the next lookup with a different
//! argument pair, a final unconditional call with the
//! surviving pair, and the last lookup's result
//! returned), but the record's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_frame_word, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0823bdb4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823bdbc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823bdc8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823c564(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823c5de(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0823c6e2(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude. The frame address escapes
    // only as integer FFI arguments (the record base).
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let base = frame as u32 + 892;
    write_frame_word(frame, 884, a3);
    unsafe { ext_0823bdb4(base, a1, a2, a3) };
    let mut v1 = read_frame_word(frame, 884);
    let mut v2 = a2;
    let mut res = unsafe { ext_0823bdc8(base, v1, v2, a3) };
    if res == 0 {
        v1 = a0;
        v2 = a1;
        res = unsafe { ext_0823c564(base, v1, v2, a3) };
        if res == 0 {
            v1 = a2;
            res = unsafe { ext_0823c5de(base, v1, v2, a3) };
        }
    }
    unsafe { ext_0823bdbc(base, v1, v2, a3) };
    res
}
