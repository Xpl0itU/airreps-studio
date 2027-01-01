//! S865 stock function at 0x0828f5bc — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0828/app_fn_0828f5bc.c`. Written to the
//! Task IX idiom standard v2: the stream-field loads
//! and stores go through the shared JD volatile
//! helpers, each FFI call in its own unsafe block,
//! control flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NC2C /
//! adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (callee 0x0828d860 runs on the entry arguments; a
//! null first argument returns 0; the log callee
//! reports message 0x06035368 with the second
//! argument as its value; a byte at the third
//! argument's +41 other than 1 returns 0; a nonzero
//! low halfword of (second argument - 0x60) XOR the
//! third argument runs the report callee 0x081fc7fc;
//! a zero halfword at the third argument's +140 is
//! replaced by 0x102; the initialiser 0x0828f5a4
//! then runs on the third argument with the first
//! callee's result — a nonzero result is returned,
//! and when the +140 halfword was already nonzero
//! the zero result is returned directly, otherwise
//! byte 1 is stored at +142 first), but the fields'
//! meanings are not established, so the entry keeps
//! its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, write_byte_wide, write_halfword_wide};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828d860(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f5a4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828f5bc(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let first = unsafe { ext_0828d860(a0, a1, a2, a3) };
    if a0 == 0 {
        return 0;
    }
    unsafe { ext_081fc310(0x0830F7D5, 0x06035368, 3, a1) };
    if read_byte(a2 + 41) != 1 {
        return 0;
    }
    let mut arg2 = 3;
    let mut arg3 = a1;
    if ((a1.wrapping_sub(0x60) ^ a2) & 0xFFFF) != 0 {
        unsafe { ext_081fc7fc(0, 0x060E27BF, 0x060E2768, 0x579) };
        arg2 = 0x060E2768;
        arg3 = 0x579;
    }
    let existing = read_halfword_wide(a2 + 140);
    let had_halfword = if existing != 0 {
        1
    } else {
        write_halfword_wide(a2 + 140, 0x102);
        // Stock loads 0x102 into r3 to store it (0x0828f60c),
        // so the initialiser's last argument is 0x102 on
        // this path, not the value r3 held before.
        arg3 = 0x102;
        0
    };
    let init = unsafe { ext_0828f5a4(a2, first, arg2, arg3) };
    // Stock calls the initialiser with bl and tests the
    // result afterwards (0x0828f618-0x0828f622); the call
    // must stay a call — if it is emitted as an exit tail
    // branch the runner executes the callee body instead
    // of the call abstraction, which is a different
    // behaviour. The unconditional re-read of the +140
    // halfword below keeps the call out of tail position
    // on every path (the compiler otherwise splits the
    // call and tail-branches the already-nonzero path);
    // the re-read is unobservable — the initialiser does
    // not write +140, so it yields the value already in
    // `existing`, and only writes are compared.
    let after = read_halfword_wide(a2 + 140);
    if init == 0 && had_halfword == 0 && after == 0x102 {
        write_byte_wide(a2 + 142, 1);
    }
    init
}
