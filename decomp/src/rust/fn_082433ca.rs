//! S865 stock function at 0x082433ca — Rust port (Task IR7)
//! of the Task IJ4 readability rewrite in
//! `src/app/0824/app_fn_082433ca.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, the record's three argument words are
//! stored with plain writes in one scoped block (the
//! C's stores there are plain; the fn_081e95cc
//! precedent), its in-place byte edits are volatile
//! through the shared JD frame helpers, each FFI call
//! in its own unsafe block, control flow in safe code.
//! The frame byte read has no shared JD helper; the
//! private read_frame_byte below mirrors the shared
//! helpers' shape and is flagged in RESULTS-IR7 as a
//! JD2 shared-home candidate. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! record at frame +1000 holds the three argument
//! words; six callee rounds run over the record and its
//! +4 slot with the constants 0x56 and 0x17, each
//! nonzero result returned immediately; between rounds
//! the record's first byte takes the first argument
//! word's bit 0 in its own bit 0, and the +4 byte takes
//! the word's bit 1 in its bit 7; the final callee's
//! result is returned), but the record's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_frame_byte;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08242f58(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08242f66(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08243082(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile byte read from the frame at `off` —
/// private: shared/mod.rs has the frame writers but no
/// frame byte reader (JD2 candidate, RESULTS-IR7).
#[inline(always)]
fn read_frame_byte(frame: *const u8, off: usize) -> u32 {
    unsafe { core::ptr::read_volatile(frame.add(off)) as u32 }
}

#[no_mangle]
pub extern "C" fn fn_082433ca(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude. The frame address escapes
    // only as integer FFI arguments.
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
        // The record's argument words: plain stores in
        // the C, plain writes here.
        core::ptr::write(frame.add(1000) as *mut u32, a0);
        core::ptr::write(frame.add(1004) as *mut u32, a1);
        core::ptr::write(frame.add(1008) as *mut u32, a2);
    }
    let f0 = frame as u32 + 1000;
    let f4 = f0 + 4;
    let mut v = unsafe { ext_08242f58(a0, 0x56, f0, 1) };
    if v != 0 {
        return v;
    }
    write_frame_byte(frame, 1000, ((read_frame_byte(frame, 1000) & !1) | (a1 & 1)) as u8);
    v = unsafe { ext_08242f66(a0, 0x56, f0, 1) };
    if v != 0 {
        return v;
    }
    v = unsafe { ext_08243082(a0, 1, f0, 1) };
    if v != 0 {
        return v;
    }
    v = unsafe { ext_08242f58(a0, 0x17, f4, 1) };
    if v != 0 {
        return v;
    }
    write_frame_byte(frame, 1004, ((read_frame_byte(frame, 1004) & !0x80) | (((a1 >> 1) << 7) & 0x80)) as u8);
    v = unsafe { ext_08242f66(a0, 0x17, f4, 1) };
    if v != 0 {
        return v;
    }
    unsafe { ext_08243082(a0, v, f4, 1) }
}
