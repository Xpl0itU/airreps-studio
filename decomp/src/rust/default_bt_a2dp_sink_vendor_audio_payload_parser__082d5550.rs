//! S865 stock function at 0x082d5550 — Rust port (Task
//! NC3-5550) of the C source of record in
//! `src/bt/lc/default_bt_a2dp_sink_vendor_audio_payload_parser__082d5550.c`.
//! Written to the Task IX idiom standard v2: each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-NC3-5550 / adjudication-nc3-5550.json).
//!
//! Understanding: full — the default (empty) A2DP
//! sink vendor audio-payload parser: it only logs
//! its own name string through the log callee and
//! the report callee 0x08267dd4 (line 0xB6), parsing
//! nothing. Stock tail-calls the report callee after
//! popping its frame, so the callee's return value
//! is this function's result (unlike the sibling
//! frame-size parser at 0x082d5528, which returns 0).

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn default_bt_a2dp_sink_vendor_audio_payload_parser__082d5550(
    _a0: u32,
    _a1: u32,
    _a2: u32,
    a3: u32,
) -> u32 {
    unsafe { ext_081fd344(1, 0x08330F1A, 0, a3) };
    unsafe { ext_08267dd4(0x0832E881, 0x08330EFD, 0xB6, a3) }
}
