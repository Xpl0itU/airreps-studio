//! S865 stock function at 0x08294bc0 — Rust port (Task
//! IR9) of the Task IJ4 readability rewrite in
//! `src/app/0829/build_frame_record_dispatch__08294bc0.c`.
//! Written to the Task IX idiom standard v2: the frame
//! stores go through the shared JD frame helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR9
//! / adjudication-ir9.json).
//!
//! Understanding: full — a dispatch record is built in
//! place at frame +976 (a callee first initialises the
//! record body at +980; the record then receives two
//! fixed code addresses at +988 and +996, the object's
//! +36 word at +1000, the kind halfword 7 at +992 and
//! the object pointer at +1004) and is dispatched
//! through two callees with the second argument and
//! kind 7; the last callee's result is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_frame_halfword, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08284044(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn build_frame_record_dispatch__08294bc0(
    a0: u32,
    a1: u32,
    _a2: u32,
    a3: u32,
) -> u32 {
    // The C's 2048-byte local frame; only the first
    // 1024 bytes are zeroed, as in the C.
    let mut frame = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (the volatile loop is the chain-
    // honest initialisation; see the v2 standard §2).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let rec = (bp as u32) + 976 + 4;
    unsafe { ext_082665c0(rec, 0, 0x10, a3) };
    write_frame_word(bp, 988, 0x08294C05);
    write_frame_word(bp, 996, 0x0832E230);
    write_frame_word(bp, 1000, read_word(a0 + 36));
    write_frame_halfword(bp, 992, 7);
    write_frame_word(bp, 1004, a0);
    unsafe { ext_08283798(rec, a1, 6, 7) };
    unsafe { ext_08284044(rec, a1, 6, 7) }
}
