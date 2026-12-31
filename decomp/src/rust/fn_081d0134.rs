//! S865 stock function at 0x081d0134 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/081d/app_fn_081d0134.c` (gen_band render).
//! Idiom standard v2; proof via fw_opt_driver_rs.py
//! (see RESULTS-NC2A).
//!
//! Understanding: full — the CCNI default callback:
//! it acks through the in-service-bit helper and the
//! channel-bit helper, in that order, passing its
//! arguments through unchanged, discards both
//! results, and tail-branches to 0x081D00FC with
//! the entry registers (OZ P1-G fix).

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081d003c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d0004(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d00fc(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081d0134(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    unsafe { ext_081d003c(a0, a1, a2, a3) };
    unsafe { ext_081d0004(a0, a1, a2, a3) };
    // OZ P1-G fix (ASM-AUDIT-P1F record 7, item (a)):
    // after the two calls stock tail-branches to
    // 0x081D00FC with the entry registers.
    // SAFETY: FFI call to the chain-bound tail target.
    unsafe { ext_081d00fc(a0, a1, a2, a3) }
}
