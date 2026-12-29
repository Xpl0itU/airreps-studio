//! S865 stock function at 0x0828e460 — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0828/app_fn_0828e460.c`. Written to the
//! Task IX idiom standard v2: the stream-field loads
//! go through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-NC2C / adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the list-search callee runs with key 0x19; a miss
//! logs message 0x06035AA5 and returns 0; a hit is
//! passed to the AVDTP helper 0x0828f28c and the
//! stream fields are then tested in sequence: field
//! +0x28 must be 1, the helper must return 0, field
//! +0x29 of 3 requires field +0x89 == 2 to return the
//! stream pointer, +0x29 of 4 returns it directly,
//! +0x29 of 1 returns 0x03FFFFF1, or 0 when the
//! signed byte at +0x40 is negative; every other
//! shape returns 0x03FFFFF1, and a nonzero helper
//! result returns 0x03FFFFFA), but the fields'
//! meanings are not established, so the entry keeps
//! its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_sbyte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc33c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827a440(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f28c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828e460(a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    let stream = unsafe { ext_0827a440(a0, 0x19, a2, a3) };
    if stream == 0 {
        unsafe { ext_081fc33c(0x0830F7CE, 0x06035AA5, 0, a3) };
        return stream;
    }
    let helper = unsafe { ext_0828f28c(stream, 0x19, a2, a3) };
    if read_byte(stream + 40) != 1 {
        return 0x03FFFFF1;
    }
    if helper != 0 {
        return 0x03FFFFFA;
    }
    let field_29 = read_byte(stream + 41);
    if field_29 == 3 {
        if read_byte(stream + 137) == 2 {
            return stream;
        }
        return 0x03FFFFF1;
    }
    if field_29 == 4 {
        return stream;
    }
    if field_29 != 1 {
        return 0x03FFFFF1;
    }
    // Field +0x29 == 1: the signed byte at +0x40 picks
    // between the error word and 0.
    if read_sbyte(stream + 64) < 0 {
        0
    } else {
        0x03FFFFF1
    }
}
