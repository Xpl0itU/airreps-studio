//! S865 stock function at 0x081e6128 — Rust port (Task IR7)
//! of the Task IJ2 readability rewrite in
//! `src/app/081e/app_fn_081e6128.c`. Written to the Task
//! IX idiom standard v2: the one volatile access goes
//! through the shared JD helper, each FFI call in its
//! own unsafe block, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! callee runs on all four arguments and only the
//! result 2 continues: the word in the fixed cell
//! 0x1423035C feeds a second callee, a nonzero result
//! is returned, else a third callee runs and the
//! constant 0x0601B3D0 + 0x36 is returned; any other
//! first result is returned directly), but the cell's
//! role is not established, so the entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_word;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308f00(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309630(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The fixed cell the second callee works on.
const CELL: u32 = 0x1423035C;

#[no_mangle]
pub extern "C" fn fn_081e6128(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let v = unsafe { ext_08309630(a0, a1, a2, a3) };
    if v != 2 {
        return v;
    }
    let w = read_word(CELL);
    let t = unsafe { ext_08308f00(w, a1, a2, CELL) };
    if t != 0 {
        return t;
    }
    unsafe { ext_08309e10(0x0833936C, 0x0601B39A, 0, CELL) };
    // Task OI: stock tail-branches to 0x08267e20 with
    // (0x0601B3D0 + 0x36, 0x0601B3D0, 0x204, CELL); the
    // port returned the constant. See the C twin.
    unsafe { ext_08267e20(0x0601B3D0 + 0x36, 0x0601B3D0, 0x204, CELL) }
}
