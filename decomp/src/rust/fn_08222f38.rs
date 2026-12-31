//! S865 stock function at 0x08222f38 — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/0822/app_fn_08222f38.c`. Written to the Task
//! IX idiom standard v2: the list nodes and state bytes
//! are read through the shared JD volatile helpers (the
//! node's type byte through read_sbyte / read_sbyte_wide
//! — the signed load the C spells out), each FFI call
//! in its own unsafe block, the walk in safe code. The
//! state-table address arithmetic is the C's: the
//! signed index shifted by 3, wrapping. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! linked list at the word in 0x14235128 +48 is walked;
//! each node's signed type byte indexes a state table
//! at 0x14235088, and the first node in state 3 is
//! claimed — its state set to 4, the node published at
//! 0x14235050, a notify pair run — and its
//! sign-extended type byte returned; a list that ends
//! returns the first argument), but the list's meaning
//! is not established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_sbyte, read_sbyte_wide, read_word, write_byte, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08309850(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309ea0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const HEAD_CELL: u32 = 0x14235128;
const STATE_TBL: u32 = 0x14235088;
const CLAIM_CELL: u32 = 0x14235050;
const HEAD2_CELL: u32 = 0x142351F4;

#[no_mangle]
pub extern "C" fn fn_08222f38(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut node = read_word(HEAD_CELL + 48);
    while node != 0 {
        let idx = read_sbyte(node);
        let slot = STATE_TBL.wrapping_add((idx << 3) as u32);
        let st = read_byte(slot);
        if st != 3 {
            node = read_word(node + 48);
            continue;
        }
        write_byte(slot, 4);
        write_word(CLAIM_CELL, node);
        let head = read_word(HEAD2_CELL);
        let u = unsafe { ext_08309ea0(a0, 0x00000004, idx as u32, HEAD2_CELL) };
        unsafe { ext_08309850(head, 0x00000001, u, 0) };
        // OC Phase 1 (NX R1 F23): stock loads ip from the
        // word at node + 0x24 and ends in bx ip with
        // (sign-extended type byte, 1, 0x81, 0).
        let fp_addr = read_word(node + 0x24);
        let fp: extern "C" fn(u32, u32, u32, u32) -> u32 =
            unsafe { core::mem::transmute(fp_addr) };
        return fp(read_sbyte_wide(node), 0x00000001, 0x00000081, 0);
    }
    a0
}
