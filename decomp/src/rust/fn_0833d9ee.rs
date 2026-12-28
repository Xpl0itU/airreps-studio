//! S865 stock function at 0x0833d9ee — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/0833/app_fn_0833d9ee.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers, no callees, control
//! flow in safe code. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR7 / adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! sorted doubly-linked list insertion, per the IJ3
//! header: the new node's key is the word at the second
//! argument; the walk from the list head at the first
//! argument +8 follows +4 links while the next node's
//! key is at most the new key, the key + 1 == 0 case
//! taking the head at +16 directly; the node is then
//! spliced in with the four link stores in the C's
//! order, its +16 takes the list head, and the head's
//! count word is incremented; the head is returned),
//! but the list's role is not established, so the entry
//! keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word};

#[no_mangle]
pub extern "C" fn fn_0833d9ee(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let key = read_word(a1);
    let mut node: u32;
    if key + 1 == 0 {
        node = read_word(a0 + 16);
    } else {
        node = a0 + 8;
        loop {
            let cur = node;
            node = read_word(cur + 4);
            let k = read_word(node);
            if k > key {
                node = cur;
                break;
            }
        }
    }
    let nxt = read_word(node + 4);
    write_word(a1 + 4, nxt);
    write_word(nxt + 8, a1);
    write_word(a1 + 8, node);
    write_word(node + 4, a1);
    write_word(a1 + 16, a0);
    let cnt = read_word(a0);
    write_word(a0, cnt + 1);
    a0
}
