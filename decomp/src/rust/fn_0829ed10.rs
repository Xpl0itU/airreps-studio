//! S865 stock function at 0x0829ed10 — Rust port (Task
//! IR9) of the Task IJ4 readability rewrite in
//! `src/app/0829/app_fn_0829ed10.c`. Written to the Task
//! IX idiom standard v2: all memory access through the
//! shared JD volatile helpers, each FFI call in its own
//! unsafe block, control flow in safe code. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the end of the first argument's counted buffer is
//! derived from its head halfword; a lookup callee
//! receives the byte just before the buffer's tail —
//! on lookup failure a fixed pair is logged and the
//! function returns 0; on success two fields of the
//! found record are cleared and a probe callee runs
//! over it — probe failure returns 1, success runs a
//! final callee and returns 0), but the record's
//! meaning is not established, so the entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, write_byte, write_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0829b938(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0829ed10(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let end = read_halfword_wide(a0).wrapping_add(a0);
    let u = unsafe { ext_082d0ab0(read_byte(end - 3), a1, a2, end) };
    unsafe { ext_081fd344(0, 0x060C3CCD, 0, end) };
    if u == 0 {
        unsafe { ext_08267dd4(0x0832E881, 0x0832EE9A, 0x168, end) };
        return 0;
    }
    write_byte(u + 658, 0);
    write_halfword(u + 648, 0);
    let v = unsafe { ext_0829b938(read_byte(u + 4), 0, 0, 0xFF) };
    if v == 0 {
        return 1;
    }
    unsafe { ext_08309150(a0, 0, 0, 0xFF) };
    0
}
