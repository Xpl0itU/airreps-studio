//! S865 stock function at 0x0820e544 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0820/app_fn_0820e544.c` (gen_band render).
//! Idiom standard v2; proof via fw_opt_driver_rs.py
//! (see RESULTS-NC2A).
//!
//! Understanding: full — it builds a mic-user
//! descriptor in the caller's buffer (first
//! argument): a null buffer is returned from at
//! once (result 0, no log call, no writes);
//! otherwise, after the log call (module string
//! 0x08339484, id 0x06072052, level 1, second
//! argument), it writes word 0x20 at +44, byte 3 at
//! +4, word 1 at +8, the second argument's low byte
//! at +48, the name string address 0x08310904 as a
//! word at +12, word 0 at +16, byte 0 at +0, byte 2
//! at +20 and byte 0 at +56. The log call's result
//! is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_byte_wide, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const NAME_STRING: u32 = 0x08310904;

#[no_mangle]
pub extern "C" fn fn_0820e544(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    if a0 == 0 {
        return 0;
    }
    let res = unsafe { ext_08309260(0x08339484, 0x06072052, 1, a1) };
    write_word(a0 + 44, 0x20);
    write_byte_wide(a0 + 4, 3);
    write_word(a0 + 8, 1);
    write_byte_wide(a0 + 48, a1);
    write_word(a0 + 12, NAME_STRING);
    write_word(a0 + 16, 0);
    write_byte_wide(a0, 0);
    write_byte_wide(a0 + 20, 2);
    write_byte_wide(a0 + 56, 0);
    res
}
