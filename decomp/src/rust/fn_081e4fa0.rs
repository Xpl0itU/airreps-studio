//! S865 stock function at 0x081e4fa0 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/081e/app_fn_081e4fa0.c` (gen_band render).
//! Idiom standard v2; proof via fw_opt_driver_rs.py
//! (see RESULTS-NC2A).
//!
//! Understanding: partial — the ccni_send exception
//! wrapper: it reads the word at 0x14206EA8, passes
//! it with a zero second argument, the caller's
//! third argument and the block address to the send
//! callee; a non-zero result is replaced by the
//! exception string address 0x0830E56A, a zero
//! result is returned as-is.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::read_word;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0826774c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309870(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const SEND_BLOCK: u32 = 0x14206EA8;
const EXCEPTION_STRING: u32 = 0x0830E56A;

#[no_mangle]
pub extern "C" fn fn_081e4fa0(_a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    let word = read_word(SEND_BLOCK);
    let res = unsafe { ext_08309870(word, 0, a2, SEND_BLOCK) };
    if res != 0 {
        // OC Phase 1 (NX R4 F4): stock tail-calls the log
        // formatter 0x0826774c with (EXCEPTION_STRING, 0,
        // a2, entry a3 restored by the epilogue pop).
        unsafe { ext_0826774c(EXCEPTION_STRING, 0, a2, a3) }
    } else {
        res
    }
}
