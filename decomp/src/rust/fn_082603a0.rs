//! S865 stock function at 0x082603a0 — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/0826/app_fn_082603a0.c`. Written to the Task
//! IX idiom standard v2: the volatile store goes
//! through the shared JD helpers, each FFI call in its
//! own unsafe block, control flow in safe code. Proof
//! is the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! null first argument runs a logging callee with the
//! constant pair 0x060BCDB6 +0x5C / 0x060BCDB6 and code
//! 0x4F9; a second callee logs; a third's result on the
//! constant 0x08317FDB and 0x1770 is stored to the cell
//! 0x1423B3D8, passed by value and by address to two
//! further callees with 0x1770; 0x31 is returned; the
//! middle two arguments are unused), but the callees'
//! roles are not established, so the entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_word;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082219fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825f724(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309920(_: u32, _: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fa474(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The result cell.
const CELL: u32 = 0x1423B3D8;

#[no_mangle]
pub extern "C" fn fn_082603a0(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    if a0 == 0 {
        unsafe { ext_08267e20(0x060BCDB6 + 0x5C, 0x060BCDB6, 0x4F9, a3) };
    }
    unsafe { ext_08309260(0x08339008, 0x060BCE18, 0, a3) };
    // P1-L5A: stock passes a fifth, stack argument
    // 0x0825F9B1 (a code address) at [sp] to 0x8309920.
    let t = unsafe { ext_08309920(0x08317FDB, 0x1770, 0, 0, 0x0825F9B1) };
    write_word(CELL, t);
    let u = unsafe { ext_082219fc(t, 0x1770, 0, CELL) };
    unsafe { ext_0825f724(u, 0x1770, 0, CELL) };
    // P1-L5A: stock exits by tail call to 0x81fa474 with
    // r0 = 0x31, r1 = 0x14208150 (r2/r3 dead at target).
    unsafe { ext_081fa474(0x31, 0x14208150, 0, CELL) }
}
