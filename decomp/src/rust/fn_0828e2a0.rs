//! S865 stock function at 0x0828e2a0 — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828e2a0.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — A2DP alloc/remove dispatcher as rendered: mode 1 allocates through 0x0828D724 (returning 0x14000006 when the allocation is null; otherwise storing the handler word 0x0828D6B5 at the block's +152 and the block at the second argument's word, returning 0); mode 2 clears the node's +156 byte and removes it through 0x0828D7DC, returning 0; any other mode returns 0.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_byte, write_word};

extern "C" {
    fn ext_0828d724(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828d7dc(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828e2a0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    if a0 == 1 {
        // SAFETY: FFI call to the chain-bound callee.
        let block = unsafe { ext_0828d724(7, 0xA0, a2, a3) };
        if block == 0 {
            return 0x14000006;
        }
        write_word(block + 152, 0x0828D6B5);
        write_word(a1, block);
        return 0;
    }
    if a0 == 2 {
        let node = read_word(a1);
        write_byte(node + 156, 0);
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_0828d7dc(node, a1, a2, a3) };
    }
    0
}
