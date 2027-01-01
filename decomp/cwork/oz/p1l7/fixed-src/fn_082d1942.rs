//! S865 stock function at 0x082d1942 — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/082d/app_fn_082d1942.c`. Written to the
//! Task IX idiom standard v2: the link-field loads
//! and stores go through the shared JD volatile
//! helpers, each FFI call in its own unsafe block,
//! control flow in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NC2C /
//! adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (callee 0x0830a250 runs first; the link pointer
//! stored at the first argument is read — a null
//! link tail-calls 0x083091c0 with the first callee's
//! result; otherwise the link's +8 word is compared
//! with the first argument's +4 word: on equality
//! the link's +8 is cleared and the matched flag is
//! set; the first argument's head word is cleared
//! either way and 0x083091c0 runs; only on a match
//! do the field-load callee 0x082d193c (on link +0x10)
//! and callee 0x08309d20 (on the link's +12 word)
//! follow, and the link pointer is returned), but
//! the link fields' meanings are not established, so
//! the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082d193c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083091c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309d20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a250(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082d1942(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let first = unsafe { ext_0830a250(a0, a1, a2, a3) };
    let link = read_word(a0);
    if link == 0 {
        return unsafe { ext_083091c0(first, a1, a2, a3) };
    }
    let link_field = read_word(link + 8);
    let head_field = read_word(a0 + 4);
    let matched = head_field == link_field;
    if matched {
        write_word(link + 8, 0);
    }
    write_word(a0, 0);
    let mid = unsafe { ext_083091c0(first, head_field, 0, a3) };
    if !matched {
        // OZ P1-L7 fix (ASM-AUDIT-P1K6 §4.3, port-only): the
        // bare `return mid` put this call in tail position and
        // the compiled blob sibcalled the veneer 0x83091c0,
        // executing its RAM body with the entry SP; stock BLs
        // the mid call with its frame live. P1-H form in Rust:
        // bind the result (above) and take a volatile post-call
        // reload so the call stays a true BL.
        let _ = read_word(a0);
        return mid;
    }
    unsafe { ext_082d193c(link + 0x10, head_field, 0, a3) };
    unsafe { ext_08309d20(read_word(link + 12), head_field, 0, a3) };
    // OZ P1-L7 fix (ASM-AUDIT-P1K6 §4.4, shared): stock's
    // matched-path exit tail-calls the veneer 0x8309150 with
    // r0 = link. See the C twin.
    unsafe { ext_08309150(link, head_field, 0, a3) }
}
