//! S865 stock function at 0x0828be3c — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/hfp_channel_register__0828be3c.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — HFP channel registration as rendered: pool-allocates a channel block through 0x082828F4 (pool 8, tag string at 0x0832DAE3, 0x126), logs it through 0x081FC2E4, returns null for a null block; otherwise zeroes 0x68 bytes through 0x0828380C, clears the +29/+30 bytes, and stores the mode byte at +28 (1 with handler word 0x0828A3DD at +40 for a zero first argument, 0 with 0x0828ACD9 for a non-zero one).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_byte, write_word};

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082828f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828380c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn hfp_channel_register__0828be3c(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    // SAFETY: FFI call to the chain-bound callee.
    let block = unsafe { ext_082828f4(8, 0x0832DAE3, 0x126, a3) };
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_081fc2e4(0x0832D44F, 0x0602FE22, 1, block) };
    if block == 0 {
        return block;
    }
    // SAFETY: FFI call to the chain-bound callee.
    unsafe { ext_0828380c(block, 0, 0x68, block) };
    write_byte(block + 29, 0);
    write_byte(block + 30, 0);
    if a0 != 0 {
        write_byte(block + 28, 0);
        write_word(block + 40, 0x0828ACD9);
    } else {
        write_byte(block + 28, 1);
        write_word(block + 40, 0x0828A3DD);
    }
    block
}
