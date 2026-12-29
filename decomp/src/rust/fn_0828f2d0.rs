//! S865 stock function at 0x0828f2d0 — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0828/app_fn_0828f2d0.c`. Written to the
//! Task IX idiom standard v2: the stream-field loads
//! go through the shared JD volatile helper, the FFI
//! call in its own unsafe block, control flow in safe
//! code. The render's flag arithmetic after the log
//! call reduces to the comparisons the port states
//! directly (byte +0x29 in {3, 4} gates the test, and
//! the +0x89 test is an equality with 2). Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NC2C /
//! adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the log callee reports message 0x060350A6 with
//! the stream byte at +41 as its value argument;
//! the function then returns 1 exactly when the byte
//! at +41 is 3 or 4 and the byte at +137 is 2, and 0
//! otherwise), but the fields' meanings are not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_byte;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828f2d0(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let field_29 = read_byte(a0 + 41);
    unsafe { ext_081fc310(0x0830F7D5, 0x060350A6, 2, field_29) };
    if field_29 != 3 && field_29 != 4 {
        return 0;
    }
    if read_byte(a0 + 137) == 2 {
        1
    } else {
        0
    }
}
