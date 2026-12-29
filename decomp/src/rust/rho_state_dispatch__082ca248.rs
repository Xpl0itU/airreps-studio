//! S865 stock function at 0x082CA248 — Rust port
//! (Task NE-T3) of the C-semantic conversion in
//! `src/bt/dm2l/lm/rho_state_dispatch__082ca248.c`.
//! NE-T1 spot-checked the C view against the bytes
//! (entry, guard, TBB range, all 5 case bodies) with no
//! divergence; full re-verification was the DQ
//! differential recorded in the C header. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NE-T3 /
//! adjudication-ne-t3.json).
//!
//! Understanding (NE-T1 §2.4): an LM-side state machine
//! invoked through a table (no BL callers). The object
//! pointer is [0x14242DCC]. Guard: the callee
//! 0x082D2D38 on [obj+4] returning 0 ends the call with
//! return 1. Otherwise the state byte at [arg0] is
//! logged and dispatched: >4 asserts (file 0x0832E881
//! line 0xF9) and returns 0; states 0..4 run their case
//! bodies (transcribed from the C below), storing the
//! next state back at [arg0] and a halfword result at
//! [arg0+8]; states 3/4 also write the side byte at
//! obj+591 from a looked-up entry. Nothing here issues
//! a disconnect; no path from the rollback globals into
//! this function's inputs was established (NE-T1 §2.4).
//!
//! Callee argument registers that the C candidate
//! carries as leftover locals are forwarded here in the
//! same shape; the steered returns depend on the callee
//! target and occurrence, as in every gated port.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;
#[path = "shared/handover_cluster.rs"]
mod handover_cluster;

use handover_cluster::{DISPATCH_OBJ_SIDE_BYTE_OFF, DISPATCH_OBJ_TABLE_OFF, RHO_DISPATCH_OBJ_CELL};
use shared::{read_byte, read_halfword_wide, read_word, write_byte_wide, write_halfword_wide};

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0829b5ce(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0829b5d8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0829bd84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abd62(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082ca1e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082ca21c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf614(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf654(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2854(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2868(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d287c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2d38(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2e18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Log id for the entry log call.
const LOG_ID: u32 = 0x060C971E;
/// Assert helper's file / string arguments.
const ASSERT_FILE: u32 = 0x0832E881;
const ASSERT_STR: u32 = 0x083304DD;

/// The common step of states 0 (else arm) and 1: query
/// code 5, store the halfword result, advance the state
/// to 2, return 1. One scoped FFI block, as in the C's
/// shared block at 0x082CA2AE.
#[inline(always)]
fn common_step(record: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    let hw = unsafe { ext_082cf654(5, fwd1, fwd2, fwd3) };
    write_halfword_wide(record + 8, hw);
    write_byte_wide(record, 2);
    1
}

#[no_mangle]
pub extern "C" fn rho_state_dispatch__082ca248(
    record: u32,
    _fwd1: u32,
    fwd2: u32,
    fwd3: u32,
) -> u32 {
    let obj = read_word(RHO_DISPATCH_OBJ_CELL);
    // FFI call: the guard on the object's +4 byte.
    let guard = unsafe { ext_082d2d38(read_byte(obj + 4), record, fwd2, fwd3) };
    if guard == 0 {
        return 1;
    }
    let state = read_byte(record);
    // FFI call: the entry log (state byte as its last
    // argument, as in the C).
    unsafe {
        ext_081fd344(0, LOG_ID, 1, state);
    }
    let state = read_byte(record);
    if state > 4 {
        // FFI call: assert helper, line 0xF9; the C then
        // returns 0 with the state unchanged.
        unsafe {
            ext_08267dd4(ASSERT_FILE, ASSERT_STR, 0xF9, state);
        }
        return 0;
    }
    match state {
        0 => {
            let flag = read_byte(obj + 5);
            if flag == 1 {
                // FFI call: query code 9; the state byte
                // is stored back with the flag's value
                // (1 — the state stays 1, NE-T1 §2.4).
                let hw = unsafe { ext_082cf654(9, LOG_ID, 1, state) };
                write_byte_wide(record, flag);
                write_halfword_wide(record + 8, hw);
                1
            } else {
                common_step(record, LOG_ID, 1, state)
            }
        }
        1 => {
            let obj4 = read_byte(obj + 4);
            let word12 = read_word(record + 12);
            // FFI group: the state-1 callees in the C's
            // order; the object pointer is reloaded
            // between the second and third, as in the C.
            let key = read_byte(record + 1);
            let mid = unsafe {
                ext_082cf614(obj4, 0, 9, word12);
                ext_082d2e18(record, key, 9, word12)
            };
            let obj_reloaded = read_word(RHO_DISPATCH_OBJ_CELL);
            // FFI call: the third state-1 callee.
            unsafe {
                ext_082ca1e8(obj_reloaded, key, mid, word12);
            }
            common_step(record, key, 9, word12)
        }
        2 => {
            let word12 = read_word(record + 12);
            let obj4 = read_byte(obj + 4);
            let word584 = read_word(obj + 584);
            let key = read_byte(record + 1);
            // FFI group: the state-2 callees in the C's
            // order.
            let mid = unsafe {
                ext_082cf614(obj4, 0, 5, word12);
                ext_082d2e18(record, word584, key, word12)
            };
            let obj_reloaded = read_word(RHO_DISPATCH_OBJ_CELL);
            // FFI call: the follow-up callee.
            unsafe {
                ext_082ca21c(obj_reloaded, word584, key, mid);
            }
            // The pair of code-8 queries, re-queried on
            // the taken branch exactly as the C: the
            // second callee's fresh result is used when
            // the first value is <= the second, else the
            // first callee is re-queried (the C's
            // unsigned compare at 0x082CA2F6; NE-T1
            // §2.4 describes the shape as the smaller of
            // the pair — the branch structure here is
            // the C's, transcribed).
            // FFI group: the pair.
            let (first, second) = unsafe {
                (
                    ext_0829b5d8(8, word584, key, mid),
                    ext_082abd62(8, word584, key, mid),
                )
            };
            // FFI call: the branch's re-query.
            let hw = if first <= second {
                unsafe { ext_082abd62(8, word584, key, mid) }
            } else {
                unsafe { ext_0829b5d8(8, word584, key, mid) }
            };
            write_halfword_wide(record + 8, hw);
            write_byte_wide(record, 3);
            0
        }
        3 => {
            let key = read_byte(record + 1);
            let table = read_word(RHO_DISPATCH_OBJ_CELL) + DISPATCH_OBJ_TABLE_OFF;
            // FFI call: the first lookup.
            let hit = unsafe { ext_082d2854(table, key, 0x13, fwd3) };
            if hit != 0 {
                let word12 = read_word(record + 12);
                let obj4 = read_byte(obj + 4);
                // FFI group: the hit-arm callees in the
                // C's order; the object cell is reloaded
                // before the third, as in the C.
                let mid = unsafe {
                    ext_0829b5ce(obj4, 1, word12, fwd3);
                    ext_082d2e18(record, 1, word12, fwd3)
                };
                let obj_reloaded = read_word(RHO_DISPATCH_OBJ_CELL);
                // FFI group: the remaining hit-arm
                // callees and the code-8 query.
                let hw = unsafe {
                    ext_0829bd84(mid, obj_reloaded, word12, fwd3);
                    ext_08309150(hit, obj_reloaded, word12, fwd3);
                    ext_082abd62(8, obj_reloaded, word12, fwd3)
                };
                write_halfword_wide(record + 8, hw);
                write_byte_wide(record, 4);
                0
            } else {
                let table2 = read_word(RHO_DISPATCH_OBJ_CELL) + DISPATCH_OBJ_TABLE_OFF;
                // FFI call: the second lookup.
                let found = unsafe { ext_082d2868(table2, key, 0x13, fwd3) };
                if found == 0 {
                    // Miss on both: return 0, state
                    // unchanged, as in the C.
                    return 0;
                }
                // The byte at found + halfword(found) + 2
                // goes to the object's side byte (the
                // C's read shape).
                let off = read_halfword_wide(found);
                let byte = read_byte(found + off + 2);
                write_byte_wide(obj + DISPATCH_OBJ_SIDE_BYTE_OFF, byte);
                // FFI call: free the found entry.
                unsafe {
                    ext_08309150(found, key, 0x13, fwd3);
                }
                2
            }
        }
        _ => {
            // State 4.
            let table = read_word(RHO_DISPATCH_OBJ_CELL) + DISPATCH_OBJ_TABLE_OFF;
            // FFI call: the state-4 lookup (key 0xF,
            // length 6).
            let hit = unsafe { ext_082d287c(table, 0xF, 6, fwd3) };
            if hit == 0 {
                return 0;
            }
            let off = read_halfword_wide(hit);
            let value = read_byte(hit + off + 1) as u8;
            let mapped = match value {
                0 => 0,
                4 => 0x35,
                5 => 0x28,
                6 => 0x3A,
                _ => {
                    // FFI call: assert helper, line 0xEF.
                    // The C then frees the entry and
                    // returns 2 WITHOUT storing the side
                    // byte — preserved exactly.
                    unsafe {
                        ext_08267dd4(ASSERT_FILE, ASSERT_STR, 0xEF, value as u32);
                        ext_08309150(hit, 0xF, 6, fwd3);
                    }
                    return 2;
                }
            };
            write_byte_wide(obj + DISPATCH_OBJ_SIDE_BYTE_OFF, mapped as u32);
            // FFI call: free the entry.
            unsafe {
                ext_08309150(hit, 0xF, 6, fwd3);
            }
            2
        }
    }
}
