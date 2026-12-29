//! S865 stock function at 0x0826DF18 — Rust port
//! (Task NE-T3) of the C-semantic conversion in
//! `src/app/0826/bt_hci_rho_rollback_rx_queue__0826df18.c`,
//! with ONE deliberate divergence from that C view,
//! proven from the stock bytes by NE-T1 (§1.1):
//!
//! DIVERGENCE (C view suspected defect, NE-T1 finding):
//! the C predicates the node+0x12 flag clear on bit 7
//! (`b & 0x80`); the stock bytes at 0x0826DF5C test
//! bit 0 (`lsls r2, r3, #0x1f` moves bit 0 to the sign
//! bit, the clear is `itt mi`). This port follows the
//! STOCK BYTES (bit 0). The readings diverge observably
//! when bit0=1/bit7=0: stock clears bit 0, the C view
//! leaves the byte. The C view is NOT fixed here (it is
//! the baseline of record); the divergence is recorded
//! in RESULTS-NE-T3.
//!
//! Behaviour otherwise as the C: while the queue word
//! at 0x14241415 reads nonzero, fetch each node through
//! 0x08281EBA, log it, clear the flag bit, and requeue
//! it to [0x142416FC]+0x20 bracketed by the
//! 0x0829688C/0x082968CC pair (inferred lock/unlock).
//! PRESERVED SUSPECTED BUG (NE-T1 §2.3): the rollback
//! does not free queued RX nodes — it moves them to the
//! requeue list and resets the RHO RX state (queue word
//! left as drained, flag bytes 0x1424141A/19 cleared,
//! slot buffer freed via 0x082824B0 tag 0x0832C050 line
//! 0xE1, slot cleared), then tail-calls 0x08283348
//! (sets bit 1 of [0x142418C4] with a notify; consumer
//! unknown). Preserved exactly; not a fix target.
//!
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-NE-T3 /
//! adjudication-ne-t3.json). Note the baseline C view
//! carries the bit-7 reading, so a differential case
//! seeding bit0=1/bit7=0 at node+0x12 is EXPECTED to
//! diverge from the C candidate while matching stock;
//! the gate configuration is the stock bytes (the
//! driver's original side), as for every record.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;
#[path = "shared/handover_cluster.rs"]
mod handover_cluster;

use handover_cluster::{
    NODE_FLAG_OFF, RHO_FLAG_19, RHO_FLAG_1A, RHO_LIST_HEAD_CELL, RHO_QUEUE_WORD, RHO_SLOT,
};
use shared::{read_byte, read_word, write_byte_wide, write_word};

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281ea4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281eba(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082824b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283348(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0829688c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082968cc(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Log tag / id for the per-node drain log.
const LOG_TAG: u32 = 0x0830F7B1;
const LOG_ID_NODE: u32 = 0x06041201;
/// Debug-free tag / line for the slot buffer release.
const FREE_TAG: u32 = 0x0832C050;
const FREE_LINE: u32 = 0xE1;

#[no_mangle]
pub extern "C" fn bt_hci_rho_rollback_rx_queue(
    _a0: u32,
    _a1: u32,
    _a2: u32,
    _a3: u32,
) -> u32 {
    // The queue word is at an unaligned address; the C
    // reads it as a word, and so does this port (the
    // shared helper's volatile word read, as in the C).
    while read_word(RHO_QUEUE_WORD) != 0 {
        // FFI group: fetch the head node and log it.
        let node = unsafe { ext_08281eba(RHO_QUEUE_WORD, 0, 0, 0) };
        unsafe {
            ext_081fc2e4(LOG_TAG, LOG_ID_NODE, 1, node);
        }
        // STOCK BYTES (bit 0), not the C view's bit 7:
        // see the header divergence note (NE-T1 §1.1).
        let flag = read_byte(node + NODE_FLAG_OFF) as u8;
        if flag & 1 != 0 {
            write_byte_wide(node + NODE_FLAG_OFF, (flag & !1) as u32);
        }
        // FFI group: requeue the node to the list at
        // [head cell] + 0x20, bracketed by the pair
        // (inferred lock/unlock, NE-T1 §2.3).
        let list_head = read_word(RHO_LIST_HEAD_CELL);
        unsafe {
            ext_0829688c(0, 0, 0, 0);
            ext_08281ea4(list_head + 0x20, node, 0, 0);
            ext_082968cc(0, 0, 0, 0);
        }
    }
    // Teardown, in the C's order: flag 0x1A, slot buffer
    // load, flag 0x19, free if nonnull, slot clear.
    write_byte_wide(RHO_FLAG_1A, 0);
    let buf = read_word(RHO_SLOT);
    write_byte_wide(RHO_FLAG_19, 0);
    if buf != 0 {
        // FFI call: debug-free of the slot buffer.
        unsafe {
            ext_082824b0(0, buf, FREE_TAG, FREE_LINE);
        }
    }
    write_word(RHO_SLOT, 0);
    // The C's tail call to the flag-set/notify helper;
    // its result is the return, as in the C's compiled
    // tail position.
    unsafe { ext_08283348(0, 0, 0, 0) }
}
