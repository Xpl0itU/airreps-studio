//! S865 stock function at 0x08245b18 — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/0824/app_fn_08245b18.c`. Written to the Task
//! IX idiom standard v2: the register-block fields are
//! written through the shared JD volatile helpers in
//! the C's order, the conditional mode value is the
//! rewrite's own form (1 when the byte at the block
//! base is nonzero, else 3), each FFI call in its own
//! unsafe block, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced
//! (three register sub-blocks at the 0x1423A6B0 base are
//! set up in turn with the same field pattern — enable
//! byte, 0x940 halfword, a setup call carrying the
//! mode — plus a fourth pair of 0x101 halfwords and a
//! final call keyed by the byte at 0x1423A680 +20; 0 is
//! returned), but the block's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte_wide, write_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0824554c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082455be(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08245604(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082458c8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const G: u32 = 0x1423A6B0;

#[no_mangle]
pub extern "C" fn fn_08245b18(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let b = read_byte(G);
    let mode = if b != 0 { 1 } else { 3 };
    write_halfword(G + 158, 1);
    write_byte_wide(G + 160, 1);
    write_halfword(G + 162, 0x940);
    unsafe { ext_08245604(G, 2, 4, mode) };
    write_halfword(G + 554, 1);
    write_byte_wide(G + 556, 1);
    write_halfword(G + 558, 0x940);
    unsafe { ext_082455be(G, 4, mode, mode) };
    write_halfword(G + 950, 0x102);
    write_halfword(G + 954, 0xD3F);
    write_byte_wide(G + 952, 1);
    unsafe { ext_082458c8(G, 4, mode, 0xD3F) };
    write_halfword(G + 10, 0x101);
    write_halfword(G + 12, 0x101);
    let b20 = read_byte(0x1423A680 + 20);
    unsafe { ext_0824554c(G, b20, mode, 0x1423A680) };
    0
}
