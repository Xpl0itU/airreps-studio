//! S865 stock function at 0x082a60ea — Rust port (Task IR7)
//! of the Task IJ2 readability rewrite in
//! `src/app/082a/app_fn_082a60ea.c`. Written to the Task
//! IX idiom standard v2: the volatile accesses go
//! through the shared JD helpers, each FFI call in its
//! own unsafe block, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! lookup callee with the constants 0x0C38 and 2
//! returns a record — null returns 1 — whose length
//! halfword gives its end; the byte 2 is stored at the
//! end +6 and two callees run over the first argument
//! and the record with the end; 0 is returned), but the
//! record's role is not established, so the entry keeps
//! its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_halfword_wide, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abdb2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082a60ea(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    let v = unsafe { ext_082abdb2(0x0C38, 2, a2, a3) };
    if v == 0 {
        return 1;
    }
    let p = v + read_halfword_wide(v);
    write_byte(p + 6, 2);
    unsafe { ext_08309150(a0, 2, 2, p) };
    unsafe { ext_082abc2c(v, 2, 2, p) };
    0
}
