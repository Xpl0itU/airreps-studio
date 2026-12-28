//! S865 stock function at 0x08257594 — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/0825/app_fn_08257594.c`. Written to the Task
//! IX idiom standard v2: the fixed state block at
//! 0x1423B1C0 is read and written through the shared JD
//! volatile helpers with named offsets, each FFI call
//! in its own unsafe block, control flow in safe code.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! state word at block +4 gates the whole body: clear
//! returns the first argument untouched; a flag byte at
//! +8 selects the notify call's mode argument, 2 when
//! the flag was already set and 1 when this call sets
//! it, and a zero notify result clears the flag again;
//! the return value is the log call's result), but the
//! state block's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309850(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309ea0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const STATE_BLOCK: u32 = 0x1423B1C0;

#[no_mangle]
pub extern "C" fn fn_08257594(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let state_word = read_word(STATE_BLOCK + 4);
    if state_word == 0 {
        return a0;
    }
    let flag = read_byte(STATE_BLOCK + 8);
    let mode = if flag != 0 {
        2
    } else {
        write_byte(STATE_BLOCK + 8, 1);
        1
    };
    let u = unsafe { ext_08309ea0(a0, a1, a2, a3) };
    let v = unsafe { ext_08309850(state_word, mode, u, 0) };
    let s = unsafe { ext_08309260(0x08338F98, 0x060B37F1, 0x00000001, v) };
    if v == 0 {
        write_byte(STATE_BLOCK + 8, 0);
    }
    s
}
