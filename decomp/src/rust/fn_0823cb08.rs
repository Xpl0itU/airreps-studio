//! S865 stock function at 0x0823cb08 — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/0823/app_fn_0823cb08.c`. Written to the Task
//! IX idiom standard v2: the C's frame is a
//! function-local STATIC, so the backing store is a
//! static here too (the pack_fields_and_send__0824511c
//! precedent) — the first 1024 bytes are zeroed by an
//! explicit volatile loop in one scoped block at every
//! entry; the source record at 0x14209E82 is unpacked
//! into the destination at 0x14239D48 through the
//! shared JD volatile helpers with every reload kept as
//! its own read, the log call's stack payload is stored
//! at frame +984..+1008 through the shared JD frame
//! helpers, each FFI call in its own unsafe block,
//! control flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced
//! (seven halfwords are copied from the source record
//! into the destination's fields, two byte pairs are
//! combined into halfwords, a compute callee runs over
//! the combined values and its result is stored at
//! 0x14239D1C +36, then the destination's fields are
//! gathered into the frame payload and logged), but the
//! records' meaning is not established, so the entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{
    read_byte, read_halfword_wide, write_frame_word, write_halfword,
};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0823d38c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame backing store (the C's function-local static).
static mut FRAME: [u8; 2048] = [0; 2048];

const SRC: u32 = 0x14209E82;
const DST: u32 = 0x14239D48;
const SRC2: u32 = 0x14209E96;

#[no_mangle]
pub extern "C" fn fn_0823cb08(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let frame = core::ptr::addr_of_mut!(FRAME) as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (only the first 1024 bytes, as in
    // the C).
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    write_halfword(DST + 104, read_halfword_wide(SRC) as u16);
    write_halfword(DST + 106, read_halfword_wide(SRC + 4) as u16);
    write_halfword(DST + 110, read_halfword_wide(SRC + 6) as u16);
    write_halfword(DST + 112, read_halfword_wide(SRC + 8) as u16);
    let h10 = read_halfword_wide(SRC + 10);
    let h14 = read_halfword_wide(SRC + 14);
    write_halfword(DST + 4, h14 as u16);
    write_halfword(DST, h10 as u16);
    let b2 = read_byte(SRC2 + 2);
    let v = read_byte(SRC2 + 1) | (b2 << 8);
    write_halfword(DST + 8, v as u16);
    let v2 = read_byte(SRC2 + 9) | (read_byte(SRC2 + 10) << 8);
    write_halfword(DST + 10, v2 as u16);
    let t = unsafe { ext_0823d38c(a0, b2, v, v2) };
    write_halfword(0x14239D1C + 36, t as u16);
    write_frame_word(frame, 1008, read_halfword_wide(DST + 112));
    write_frame_word(frame, 1004, read_halfword_wide(DST + 110));
    write_frame_word(frame, 1000, read_halfword_wide(DST + 106));
    write_frame_word(frame, 996, read_halfword_wide(DST + 104));
    write_frame_word(frame, 992, read_halfword_wide(DST + 10));
    write_frame_word(frame, 988, read_halfword_wide(DST + 8));
    write_frame_word(frame, 984, read_halfword_wide(DST + 4));
    unsafe { ext_08309260(0x08339238, 0x0609D2D2, 8, read_halfword_wide(DST)) };
    0
}
