//! S865 stock function at 0x0828f1a8 — Rust port (Task
//! NC2-C) of the C source of record in
//! `cwork/fv/cand/sim/fn_0828f1a8__0828f1a8.c`.
//! Written to the Task IX idiom standard v2: the
//! global loads and store go through the shared JD
//! volatile helpers, each FFI call in its own unsafe
//! block, control flow in safe code. The render
//! tracks the argument registers across the calls
//! (the second and fourth arguments of the unlink
//! callee keep their entry values in the render's
//! model); the port keeps that tracking. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NC2C /
//! adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (after an opening log call, the loop reads the
//! head pointer at the AVDTP global 0x14241904 + 4;
//! a null head ends the function, returning the
//! global's address; otherwise the unlink callee
//! 0x08281eba runs on the head — a nonzero result is
//! reported through callee 0x0828298c with code
//! 0x66C, a zero result is reported with code 0x66E
//! and the head slot is cleared — and the loop
//! repeats), but the list's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281eba(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828298c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const AVDTP_GLOBAL: u32 = 0x14241904;
const REPORT_TAG: u32 = 0x0832DEE7;

#[no_mangle]
pub extern "C" fn fn_0828f1a8(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let head0 = read_word(AVDTP_GLOBAL + 4);
    unsafe { ext_081fc310(0x0830F7D5, 0x06035299, 1, head0) };
    loop {
        let head = read_word(AVDTP_GLOBAL + 4);
        if head == 0 {
            return AVDTP_GLOBAL;
        }
        let unlinked = unsafe { ext_08281eba(head, 0, 1, head0) };
        if unlinked != 0 {
            unsafe { ext_0828298c(6, unlinked, REPORT_TAG, 0x66C) };
        } else {
            unsafe { ext_0828298c(6, read_word(AVDTP_GLOBAL + 4), REPORT_TAG, 0x66E) };
            write_word(AVDTP_GLOBAL + 4, unlinked);
        }
    }
}
