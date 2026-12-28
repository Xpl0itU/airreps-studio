//! S865 stock function at 0x0823cce8 — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/0823/app_fn_0823cce8.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers, each FFI call in its
//! own unsafe block, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! state byte at the fixed block 0x14239D1C +35
//! dispatches: 5 sets the byte at +32 to 7 and returns
//! 5; 0x14 advances itself to 0x15 and runs a chain of
//! callees over the word at 0x14239E44 and the byte at
//! 0x14239D18, returning the last callee's result; 3
//! returns 3; anything else returns a log callee's
//! result on the state byte; no argument is used), but
//! the state machine's role is not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081d0efe(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d0f02(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e0f0c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0823cc20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309850(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The fixed state block.
const BLOCK: u32 = 0x14239D1C;

#[no_mangle]
pub extern "C" fn fn_0823cce8(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let v = read_byte(BLOCK + 35);
    if v == 5 {
        write_byte(BLOCK + 32, 7);
        return v;
    }
    if v == 0x14 {
        write_byte(BLOCK + 35, 0x15);
        let w = read_word(0x14239E44);
        unsafe { ext_08309850(w, 8, 0, 0) };
        let b = read_byte(0x14239D18);
        let mid = unsafe { ext_081e0f0c(b, 8, 0, 0x14239D18) };
        let t = unsafe { ext_08309260(0x08339238, 0x0609D4FC, 1, mid) };
        let u = unsafe { ext_081d0f02(t, 0x0609D4FC, 1, mid) };
        let x = unsafe { ext_081d0efe(u, u, 1, mid) };
        return unsafe { ext_0823cc20(8, u, x, mid) };
    }
    if v == 3 {
        return v;
    }
    unsafe { ext_08309260(0x08339238, 0x0609D53B, 1, v) }
}
