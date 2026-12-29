//! S865 stock function at 0x082111b0 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0821/bt_sink_srv_hf_call_state_change__082111b0.c`
//! (Task CX readability rewrite). Idiom standard v2:
//! each FFI call in its own unsafe block, control flow
//! in safe code. Proof via fw_opt_driver_rs.py (see
//! RESULTS-NC2A).
//!
//! Understanding: full — the sink-service HFP
//! call-state change handler's entry span: it logs
//! via the log callee with the fourth argument, then
//! tail-returns the dispatch callee's result called
//! with (1, a1, a2, a3).

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08211158(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn bt_sink_srv_hf_call_state_change__082111b0(
    _a0: u32,
    a1: u32,
    a2: u32,
    a3: u32,
) -> u32 {
    unsafe { ext_08309260(0x08339484, 0x060755C9, 0, a3) };
    unsafe { ext_08211158(1, a1, a2, a3) }
}
