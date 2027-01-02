//! S865 stock function at 0x0825e02c — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0825/app_fn_0825e02c.c` (gen_band render).
//! Idiom standard v2; proof via fw_opt_driver_rs.py
//! (see RESULTS-NC2A).
//!
//! Understanding: partial — the SpatialAudioAngle
//! loader: it looks the key string 0x083179E7 up with
//! default 0x64 through the config callee, stores
//! the result at +64 of the spatial config struct
//! at 0x1423B308, then tail-returns the config-flag
//! helper called with that value, 0x64, 0 and the
//! struct base. (The render's frame slots, including
//! the callback word written over the first slot,
//! are scaffolding: nothing reads them back.)

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_word;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08309920(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825d514(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825dc38(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const CONFIG_STRUCT: u32 = 0x1423B308;
const KEY_STRING: u32 = 0x083179E7;
const DEFAULT_VALUE: u32 = 0x64;

#[no_mangle]
pub extern "C" fn fn_0825e02c(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let value = unsafe { ext_08309920(KEY_STRING, DEFAULT_VALUE, 0, 0) };
    write_word(CONFIG_STRUCT + 64, value);
    let flagged = unsafe { ext_0825d514(value, DEFAULT_VALUE, 0, CONFIG_STRUCT) };
    unsafe { ext_0825dc38(flagged, DEFAULT_VALUE, 0, CONFIG_STRUCT) }
}
