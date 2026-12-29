//! S865 stock function at 0x0828f208 — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0828/app_fn_0828f208.c`. Written to the
//! Task IX idiom standard v2: the stream-field loads
//! and stores go through the shared JD volatile
//! helpers, each FFI call in its own unsafe block,
//! control flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NC2C /
//! adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the second argument's low halfword is stored at
//! the stream's +140; a nonzero byte at +41 returns
//! 0 at once, as does a nonzero word at +36;
//! otherwise callee 0x08279ea8 runs on the stream,
//! its result is logged through 0x081fc310 with
//! message 0x0603524F, and when the result is 0 or
//! 0x03FFFFF9 the stream's +45 byte takes the second
//! argument's low byte and its +40 word takes
//! 0x10030001; the callee result is returned), but
//! the fields' meanings are not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_byte_wide, write_halfword_wide, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08279ea8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828f208(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let field_29 = read_byte(a0 + 41);
    write_halfword_wide(a0 + 140, a2);
    if field_29 != 0 {
        return 0;
    }
    let field_24 = read_word(a0 + 36);
    if field_24 != 0 {
        return 0;
    }
    let res = unsafe { ext_08279ea8(a0, a1, a2, field_24) };
    unsafe { ext_081fc310(0x0830F7D5, 0x0603524F, 1, res) };
    if res == 0 || res == 0x03FFFFF9 {
        write_byte_wide(a0 + 45, a1);
        write_word(a0 + 40, 0x10030001);
    }
    res
}
