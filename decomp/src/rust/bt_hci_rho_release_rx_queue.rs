//! S865 stock function at 0x0826E2F8 — Rust port
//! (Task NE-T3) from the STOCK DISASSEMBLY in
//! `src/app/cluster_08268000.S` (the function's own
//! header + body). There is NO verified C view for this
//! record: it STAYS asm in the ledger (Task FM,
//! 2026-12-19) — the gate blocker on record is a Unicorn
//! backend artefact (UC_ERR_MAP at std case 9, faulting
//! the ORIGINAL stock bytes as readily as the candidate
//! in isolated runs) plus 3 uncovered blocks
//! 0x0826E374/0x0826E37A/0x0826E380, which NE-T1
//! identified as the inline drain's flag-clear at
//! node+0x12 (a bit-0 test, `lsls #0x1f`, same idiom as
//! the rollback's). This port transcribes the asm; if
//! its gate hits FM's recorded blocker it is reported
//! gate-blocked with that evidence, not forced.
//!
//! Behaviour (NE-T1 §2.3, proven from bytes):
//!   - Entry, for EVERY handle: log (tag 0x0830F7B1, id
//!     0x06040FA8, level 4; stack args arg3/arg2/stack
//!     arg, per the asm's entry stores) and zero the
//!     bytes at 0x1424141A and 0x14241419 — PRESERVED
//!     SUSPECTED BUG (NE-T1): the zeroing runs for every
//!     handle at entry, before any handle test.
//!   - Handle 0x40, stack arg != 0: full rollback via
//!     0x0826DF18 (ext_ binding to the sibling record),
//!     then the slot-free. PRESERVED: both AWS call
//!     sites pass stack arg 0x03FFFFF1 != 0, so the
//!     AWS-triggered path always takes the full
//!     rollback, never the inline drain (NE-T1 §2.3).
//!   - Handle 0x40, stack arg == 0: inline drain of the
//!     queue word at 0x14241415 — per node: log, node
//!     type byte at +0x13: 2 or 4 -> clear flag bit 0 at
//!     +0x12 (bit-0 test, NE-T1 §1.1) and requeue via
//!     0x08281EA4 to [0x142416FC]+0x20 (no lock pair on
//!     this path, per the asm); other types -> free via
//!     0x082824B0 (tag 0x0832C034, line 0xCB). Then the
//!     queue word is zeroed BYTE-WISE, and if
//!     [[0x142416FC]+0x20] != 0 the helper 0x08283348
//!     runs; then the slot-free.
//!   - Handle != 0x40, stack arg != 0: the conditional
//!     0x08283348 + slot-free only (queue NOT drained).
//!   - Handle != 0x40, stack arg == 0, arg3 == 0 or
//!     arg2 == 0: slot buffer free only (tag
//!     0x0832C08D, line 0x1F9).
//!   - Handle != 0x40, stack arg == 0, arg3 != 0 and
//!     arg2 != 0: the remap/requeue walk (semantics
//!     inferred from shape, NE-T1 §2.3): a list from
//!     0x082752BC(arg1); per step, node =
//!     0x08281AC4(count-0x13) where count is the low
//!     byte of the halfword at arg2+4; the node's bytes
//!     +1/+2 are rewritten from a matched entry in the
//!     list at [0x06040EB4] (or from arg1+0x16/+0x17 on
//!     no match), logged, and the node is requeued from
//!     node-0x13 under the 0x0829688C/0x082968CC pair;
//!     arg2 and the step counter advance by count.
//!   - Slot-free (shared tail): if [0x1424141C] != 0,
//!     free it via 0x082824B0 (tag 0x0832C08D; line
//!     0x233 from the rollback/inline paths, 0x1F9 from
//!     the free-only path) and clear the slot.
//!
//! The return value tracks the last callee result in
//! r0, the asm's exit register shape.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;
#[path = "shared/handover_cluster.rs"]
mod handover_cluster;

use handover_cluster::{
    NODE_FLAG_OFF, NODE_TYPE_OFF, RHO_FLAG_19, RHO_FLAG_1A, RHO_LIST_HEAD_CELL, RHO_QUEUE_WORD,
    RHO_SLOT,
};
use shared::{read_byte, read_halfword_wide, read_word, write_byte_wide, write_word};

extern "C" {
    fn ext_081fc2e4(
        _: u32,
        _: u32,
        _: u32,
        _: u32,
        _: u32,
        _: u32,
        _: u32,
        _: u32,
        _: u32,
    ) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826df18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082752bc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281ac4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281ea4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281eba(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082824b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283348(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0829688c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082968cc(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Log tag / ids from the function's literal pool.
const LOG_TAG: u32 = 0x0830F7B1;
const LOG_ID_ENTRY: u32 = 0x06040FA8;
const LOG_ID_NODE: u32 = 0x0604124F;
const LOG_ID_REMAP: u32 = 0x06040F1B;
const LOG_ID_REMAP_END: u32 = 0x0604124F;
const LOG_ID_NO_NODE_STR: u32 = 0x060D518B;
/// The remap log's r0 value (the pool word at +0x240,
/// loaded into sb by the asm).
const REMAP_LOG_BASE: u32 = 0x06040F1B;
/// List-head word for the remap match walk.
const REMAP_LIST_WORD: u32 = 0x06040EB4;
/// Log-format string bases (called string = base+0x4A).
const LOG_STR_REMAP: u32 = 0x060D50B8;
const LOG_STR_NO_NODE: u32 = 0x060D511D;
/// Debug-free tags / lines.
const FREE_TAG_INLINE: u32 = 0x0832C034;
const FREE_LINE_INLINE: u32 = 0xCB;
const FREE_TAG_SLOT: u32 = 0x0832C08D;
const FREE_LINE_SLOT_FULL: u32 = 0x233;
const FREE_LINE_SLOT_ONLY: u32 = 0x1F9;
/// The full-drain handle.
const HANDLE_FULL: u32 = 0x40;

/// The shared slot-free tail: free [RHO_SLOT] if
/// nonnull (with the caller's line), clear the slot.
/// Returns the last callee result, tracking r0.
#[inline(always)]
fn slot_free(ret: u32, line: u32) -> u32 {
    let buf = read_word(RHO_SLOT);
    if buf == 0 {
        return ret;
    }
    // FFI call: debug-free of the slot buffer.
    let r = unsafe { ext_082824b0(0, buf, FREE_TAG_SLOT, line) };
    write_word(RHO_SLOT, 0);
    r
}

/// The post-drain block (asm 0x0826E33E): if the requeue
/// list head is nonnull, run the flag-set/notify
/// helper; then the slot-free with the full-path line.
#[inline(always)]
fn post_drain_and_slot_free(ret: u32) -> u32 {
    let mut ret = ret;
    let head = read_word(RHO_LIST_HEAD_CELL);
    if read_word(head + 0x20) != 0 {
        // FFI call: flag-set/notify helper.
        ret = unsafe { ext_08283348(0, 0, 0, 0) };
    }
    slot_free(ret, FREE_LINE_SLOT_FULL)
}

#[no_mangle]
pub extern "C" fn bt_hci_rho_release_rx_queue(
    handle: u32,
    arg1: u32,
    mut arg2: u32,
    arg3: u32,
    stack_arg: u32,
) -> u32 {
    // Entry log, for every handle: the asm stores arg3,
    // arg2 and the stack arg into the outgoing stack
    // area before the call (preserved shape).
    // FFI call: entry log.
    let mut ret = unsafe {
        ext_081fc2e4(
            LOG_TAG, LOG_ID_ENTRY, 4, handle, arg3, arg2, stack_arg, 0, 0,
        )
    };
    // PRESERVED (header): both flag bytes zeroed for
    // every handle at entry, before the handle test.
    write_byte_wide(RHO_FLAG_1A, 0);
    write_byte_wide(RHO_FLAG_19, 0);
    if handle == HANDLE_FULL {
        if stack_arg != 0 {
            // FFI call: the full rollback (sibling
            // record, ext_ binding).
            ret = unsafe { ext_0826df18(0, 0, 0, 0) };
            return slot_free(ret, FREE_LINE_SLOT_FULL);
        }
        // Inline drain (asm 0x0826E332 loop).
        loop {
            let word = read_word(RHO_QUEUE_WORD);
            if word == 0 {
                // The queue word is zeroed byte-wise
                // (four byte stores in the asm).
                write_byte_wide(RHO_QUEUE_WORD, 0);
                write_byte_wide(RHO_QUEUE_WORD + 1, 0);
                write_byte_wide(RHO_QUEUE_WORD + 2, 0);
                write_byte_wide(RHO_QUEUE_WORD + 3, 0);
                break;
            }
            // FFI group: fetch and log the node.
            let node = unsafe { ext_08281eba(RHO_QUEUE_WORD, 0, 0, 0) };
            ret = unsafe { ext_081fc2e4(LOG_TAG, LOG_ID_NODE, 1, node, 0, 0, 0, 0, 0) };
            let node_type = read_byte(node + NODE_TYPE_OFF);
            if node_type == 2 || node_type == 4 {
                // Bit-0 flag clear (stock bytes,
                // NE-T1 §1.1), then requeue — no lock
                // pair on this path, per the asm.
                let flag = read_byte(node + NODE_FLAG_OFF) as u8;
                if flag & 1 != 0 {
                    write_byte_wide(node + NODE_FLAG_OFF, (flag & !1) as u32);
                }
                let head = read_word(RHO_LIST_HEAD_CELL);
                // FFI call: requeue.
                ret = unsafe { ext_08281ea4(head + 0x20, node, 0, 0) };
            } else {
                // FFI call: free the node.
                ret = unsafe { ext_082824b0(1, node, FREE_TAG_INLINE, FREE_LINE_INLINE) };
            }
        }
        return post_drain_and_slot_free(ret);
    }
    // Handle != 0x40.
    if stack_arg != 0 {
        // Post-drain block only; the queue is NOT
        // drained on this path (asm 0x0826E3A8 -> 33E).
        return post_drain_and_slot_free(ret);
    }
    if arg3 == 0 || arg2 == 0 {
        // Slot buffer free only.
        return slot_free(ret, FREE_LINE_SLOT_ONLY);
    }
    // Remap/requeue walk (asm 0x0826E3D0; semantics
    // inferred, NE-T1 §2.3).
    let mut count = read_halfword_wide(arg2 + 4) & 0xFF;
    // FFI call: fetch the remap list for arg1.
    let list = unsafe { ext_082752bc(arg1, 0, 0, 0) };
    if list == 0 {
        // FFI call: no-list log-format call.
        ret = unsafe { ext_081fc7fc(0, LOG_STR_REMAP + 0x4A, LOG_STR_REMAP, 0x204) };
    }
    let mut step: u32 = 0;
    loop {
        if step >= arg3 {
            return post_drain_and_slot_free(ret);
        }
        let stride = count.wrapping_sub(0x13);
        // FFI call: fetch the node for this stride.
        let node = unsafe { ext_08281ac4(stride, 0, 0, 0) };
        if node == 0 {
            // FFI group: the no-node logs, then the walk
            // retries the same step (asm loops back with
            // step and count unchanged — preserved).
            ret = unsafe {
                ext_081fc2e4(REMAP_LOG_BASE, LOG_ID_NO_NODE_STR, 0, 0, 0, 0, 0, 0, 0)
            };
            ret = unsafe { ext_081fc7fc(0, LOG_STR_NO_NODE + 0x4A, LOG_STR_NO_NODE, 0x22A) };
            continue;
        }
        let src13 = arg2 + 0x13;
        // FFI call: the copy thunk (ext_ binding per the
        // task boundary), node -> arg2+0x13 shape as the
        // asm sets it (r0=node, r1=r3=arg2+0x13, r2=stride).
        ret = unsafe { ext_08283798(node, src13, stride, src13) };
        let type_byte = read_byte(node);
        if type_byte != 2 {
            // FFI call: unexpected-type log-format call.
            ret = unsafe { ext_081fc7fc(0, LOG_STR_REMAP + 0x4A, LOG_STR_REMAP, 0x20D) };
        }
        // Match walk over the list at [REMAP_LIST_WORD].
        let head = read_word(REMAP_LIST_WORD);
        let mut advance_past = false;
        if head != 0 {
            let count_byte = read_byte(head);
            if count_byte != 0 {
                let mut j: u32 = 0;
                let mut matched = false;
                while count_byte > j {
                    let b2 = read_byte(node + 2) as u8;
                    let b1 = read_byte(node + 1);
                    let key = b1 | (((b2 & 0xF) as u32) << 8);
                    let entry = head + (j << 2);
                    let ev = read_halfword_wide(entry + 1);
                    if key == ev {
                        let ev2 = read_halfword_wide(entry + 3);
                        write_byte_wide(node + 1, ev2 & 0xFF);
                        let nb2 = (b2 & !0xF) | (((ev2 >> 8) & 0xF) as u8);
                        write_byte_wide(node + 2, nb2 as u32);
                        matched = true;
                        break;
                    }
                    j += 1;
                }
                // After the walk the asm compares the
                // list count byte against j: equal (or a
                // match that ended exactly at the count)
                // takes the fallback copy; otherwise it
                // skips it. A match breaks with j at the
                // matched index, which is < count, so the
                // fallback is skipped — the asm's shape.
                if !matched && read_byte(head) != j {
                    advance_past = true;
                }
            }
        }
        if !advance_past {
            // Fallback copy from arg1+0x16/+0x17 (asm
            // 0x0826E47A), also the head==0 / count==0
            // landing.
            let hi = read_byte(arg1 + 0x16);
            write_byte_wide(node + 1, hi);
            let lo = read_byte(arg1 + 0x17) & 0xF;
            let b2 = read_byte(node + 2) as u8;
            write_byte_wide(node + 2, ((b2 & !0xF) | (lo as u8)) as u32);
        }
        // Log the rewritten node (stack args per the
        // asm's stores: arg2, src13, node byte 0, the
        // combined +1/+2 key, the stride), then requeue
        // node-0x13 under the lock pair.
        let nb1 = read_byte(node + 1);
        let nb2 = read_byte(node + 2);
        let combined = nb1 | (((nb2 & 0xF) as u32) << 8);
        let node_b0 = read_byte(node);
        // FFI group: log, lock, requeue, unlock.
        ret = unsafe {
            ext_081fc2e4(
                REMAP_LOG_BASE,
                LOG_ID_REMAP,
                6,
                node,
                arg2,
                src13,
                node_b0,
                combined,
                stride,
            )
        };
        let head_cell = read_word(RHO_LIST_HEAD_CELL);
        // FFI group: the bracketed requeue.
        unsafe {
            ext_0829688c(0, 0, 0, 0);
            ext_08281ea4(head_cell + 0x20, node.wrapping_sub(0x13), 0, 0);
            ext_082968cc(0, 0, 0, 0);
        }
        // Advance: arg2 and the step counter gain the
        // count; the count reloads from the new arg2+4.
        arg2 += count;
        step = (step + count) & 0xFF;
        count = read_halfword_wide(arg2 + 4) & 0xFF;
        // FFI call: the step-end log (stack args are the
        // new count and step, per the asm's strd).
        ret = unsafe {
            ext_081fc2e4(
                REMAP_LOG_BASE,
                LOG_ID_REMAP_END,
                3,
                arg2,
                count,
                step,
                0,
                0,
                0,
            )
        };
    }
}
