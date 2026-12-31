//! S865 stock function at 0x0825d514 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0825/app_fn_0825d514.c` (Task FV gen_band
//! render). Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NC2A).
//!
//! Understanding: partial — the render sets up the
//! log-call argument registers (module string
//! 0x08339008, id 0x060B906F, level 1) but contains
//! no call; its only memory effect is storing the
//! word 1 at +4 of the spatial-audio config flag
//! word at 0x1423B380, and it returns 0x08339008.
//! Transcribed exactly as rendered.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_word;

const CONFIG_FLAG_WORD: u32 = 0x1423B380;

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0825d514(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    write_word(CONFIG_FLAG_WORD + 4, 1);
    // Task OY-B: re-applied OC P1B fix (was reverted) — stock
    // tail-calls the log veneer 0x08309260 with these registers.
    unsafe { ext_08309260(0x08339008, 0x060B906F, 0, CONFIG_FLAG_WORD) }
}
