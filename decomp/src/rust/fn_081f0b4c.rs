//! S865 stock function at 0x081f0b4c — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/081f/app_fn_081f0b4c.c`. Written to the Task
//! IX idiom standard v2: the C's frame is a
//! function-local STATIC, so the backing store is a
//! static here too (the pack_fields_and_send__0824511c
//! precedent) — the first 1024 bytes are zeroed by an
//! explicit volatile loop in one scoped block at every
//! entry, and the descriptor at frame +960 and the flag
//! bytes at +996.. are built through the shared JD
//! frame helpers in the C's order, each FFI call in its
//! own unsafe block, control flow in safe code. The
//! global word at 0x14230E48 is read before the first
//! callee, exactly where the C reads it, and the early
//! return tests it only after that callee. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! validation chain over the first argument's fields,
//! three of its bytes parked in the frame flag slots,
//! an error code of 9 when the third validation fails,
//! and a descriptor build on the tail when the +2
//! halfword is nonzero), but the structures' meaning is
//! not established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_word, write_frame_byte, write_frame_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081effd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f0142(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f0514(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f05a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f0654(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f4646(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f7474(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame backing store (the C's function-local static).
static mut FRAME: [u8; 2048] = [0; 2048];

const GLOBAL_CELL: u32 = 0x14230E48;

#[no_mangle]
pub extern "C" fn fn_081f0b4c(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let frame = core::ptr::addr_of_mut!(FRAME) as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (only the first 1024 bytes, as in
    // the C).
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let gval = read_word(GLOBAL_CELL);
    write_frame_word(frame, 996, 0);
    let v1 = unsafe { ext_081effd4(a0, a1, a2, GLOBAL_CELL) };
    if gval == 0 || a0 == 0 {
        return 0x0B;
    }
    let mut err = 0u32;
    let v2 = unsafe { ext_081f0142(v1, a1, a2, GLOBAL_CELL) };
    if v2 != 0 {
        let v3 = unsafe { ext_081f0514(0, a1, a2, GLOBAL_CELL) };
        if v3 == 0 {
            err = 9;
        } else {
            let b5 = read_byte(a0 + 5);
            let b0 = read_byte(a0);
            write_frame_byte(frame, 998, b5 as u8);
            let b6 = read_byte(a0 + 6);
            write_frame_byte(frame, 997, b0 as u8);
            write_frame_byte(frame, 999, b6 as u8);
            if v1 == 3 {
                let b13 = read_byte(gval + 13);
                let b14 = read_byte(gval + 14);
                if b0 != 0 {
                    unsafe { ext_081f4646(0, b13, b14, b6) };
                    unsafe { ext_081f05a0(0, b13, b14, b6) };
                } else {
                    let t = unsafe { ext_081f4646(1, b13, b14, b6) };
                    unsafe { ext_081f0654(t, b13, b14, b6) };
                }
            }
        }
    }
    let h = read_halfword_wide(a0 + 2);
    write_frame_byte(frame, 996, err as u8);
    if h == 0 {
        return err;
    }
    write_frame_word(frame, 980, read_byte(a0 + 4));
    write_frame_word(frame, 972, h);
    write_frame_word(frame, 976, 0);
    write_frame_word(frame, 964, 1);
    write_frame_word(frame, 968, read_byte(a0 + 1));
    write_frame_word(frame, 984, 1);
    write_frame_word(frame, 960, 2);
    unsafe { ext_081f7474(frame as u32 + 960 + 0x24, 4, 2, 4) };
    err
}
