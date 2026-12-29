//! S865 stock function at 0x0828b074 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828b074.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — HFP state setter as rendered: when the global state byte at 0x14208782 already equals the argument, returns the argument unchanged; otherwise logs through 0x081FC2E4, stores the argument's low byte over the state byte and returns the log result. The stock tail call to 0x08284DC0 is not modelled by the C source of record and is not ported.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte};

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const HFP_STATE_BYTE: u32 = 0x14208782;

#[no_mangle]
pub extern "C" fn fn_0828b074(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    if read_byte(HFP_STATE_BYTE) == a0 {
        return a0;
    }
    // SAFETY: FFI call to the chain-bound callee.
    let res = unsafe { ext_081fc2e4(0x0832D44F, 0x0603020B, 1, a0) };
    write_byte(HFP_STATE_BYTE, a0 as u8);
    res
}
