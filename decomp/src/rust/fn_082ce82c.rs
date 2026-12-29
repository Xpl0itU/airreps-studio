//! S865 stock function at 0x082ce82c — Rust port (Task
//! IR9) of the Task IJ readability rewrite in
//! `src/app/082c/app_fn_082ce82c.c`. Written to the Task
//! IX idiom standard v2: all memory access through the
//! shared JD volatile helpers — the global pointer at
//! 0x14242DCC is reloaded at each use, exactly as the
//! rewrite reloads it — each FFI call in its own unsafe
//! block, control flow in safe code. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a state machine on the byte at the object: a common
//! validation prologue, then state 1 resolves a table
//! entry through the global record and publishes two
//! bytes into it before flipping the state to 2, state
//! 2 resolves and announces an entry and returns the
//! state, state 0 runs a callee, stores its halfword
//! result at +8 and flips the state to 1, any other
//! state is logged and rejected), but the state
//! machine's meaning is not established, so the entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_word, write_byte, write_halfword};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082ce220(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082ce404(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf614(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf654(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2676(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2d38(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2e18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed slot holding the global record pointer.
const GLOBAL_SLOT: u32 = 0x14242DCC;

#[no_mangle]
pub extern "C" fn fn_082ce82c(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let b = read_byte(a0);
    unsafe { ext_081fd344(0, 0x060CA413, 1, b) };
    let g = read_word(GLOBAL_SLOT);
    let b4 = read_byte(g + 4);
    let v = unsafe { ext_082d2d38(b4, a0, 1, g) };
    if v == 0 {
        return 1;
    }
    let bb = read_byte(a0);
    if bb == 1 {
        let gg = read_word(GLOBAL_SLOT);
        let v3 = unsafe { ext_082d2676(gg + 0x334, 0x75, 0, bb) };
        if v3 == 0 {
            return 0;
        }
        let h = read_halfword_wide(v3);
        let gg2 = read_word(GLOBAL_SLOT);
        let bb2 = read_byte(v3.wrapping_add(h) + 5);
        write_byte(gg2 + 641, bb2 as u8);
        write_byte(gg2 + 640, bb as u8);
        unsafe { ext_08309150(v3, h, gg2, bb2) };
        // The C reads the byte at the slot's own address
        // + 251, not through the loaded pointer.
        let b251 = read_byte(GLOBAL_SLOT + 251);
        let gg3 = read_word(GLOBAL_SLOT);
        unsafe { ext_082ce220(gg3, b251, gg2, bb2) };
        let gg4 = read_word(GLOBAL_SLOT);
        let w12 = read_word(a0 + 12);
        let b4b = read_byte(gg4 + 4);
        unsafe { ext_082cf614(b4b, bb, 6, w12) };
        let b1v = read_byte(a0 + 1);
        let gg5 = read_word(GLOBAL_SLOT);
        let v5 = unsafe { ext_082d2e18(a0, b1v, 6, w12) };
        let b642 = read_byte(gg5 + 642);
        unsafe { ext_082ce404(b642, b1v, v5, w12) };
        write_byte(a0, 2);
        return 0;
    }
    if bb == 2 {
        let gg = read_word(GLOBAL_SLOT);
        let v3 = unsafe { ext_082d2676(gg + 0x334, 0x75, 1, 4) };
        if v3 == 0 {
            return 0;
        }
        unsafe { ext_08309150(v3, 0x75, 1, 4) };
        return bb;
    }
    if bb == 0 {
        let v2 = unsafe { ext_082cf654(6, a0, 1, g) };
        write_halfword(a0 + 8, v2 as u16);
        write_byte(a0, 1);
        return 1;
    }
    unsafe { ext_08267dd4(0x0832E881, 0x08330604, 0x384, g) };
    0
}
