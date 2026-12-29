//! S865 stock function at 0x082966B8 — Rust port
//! (Task NE-T3) of the C-semantic conversion in
//! `src/app/0829/aws_mce_role_scan__082966b8.c`. NE-T1
//! verified the C view AGREES with the stock bytes,
//! including the pool values and the release call's
//! stack argument 0x03FFFFF1. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NE-T3 /
//! adjudication-ne-t3.json).
//!
//! Understanding (NE-T1 §2.2 step 4): a count callee
//! (0x082757A0, mode 2) fills a local array of record
//! pointers; each record is offered to the 13 callbacks
//! in the table at 0x0832E37C as cb(record + 0x23); the
//! first nonzero callback result is logged and returned
//! immediately. If every callback on every record
//! returns 0, the 0x081FC7D8 result is stored to
//! [0x14241950], a query struct is built/sent via
//! 0x08296680(arg, flag^1 shape — the callee's business),
//! and a nonzero 0x08296680 result triggers
//! release(0x40, arg + 0x23, 0, 0, stack 0x03FFFFF1).
//! PRESERVED: that stack argument is nonzero, so this
//! call site always takes release's full rollback
//! (NE-T1 §2.3).
//!
//! The record buffer is a MaybeUninit local sized to
//! the C candidate's frame geometry (records start at
//! frame+976 of its 2048-byte model frame: 268 words);
//! the count callee writes it, this port only reads the
//! entries the count covers, in the C's order.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;
#[path = "shared/handover_cluster.rs"]
mod handover_cluster;

use handover_cluster::{
    AWS_SCAN_RESULT_WORD, RECORD_OFF_23, ROLE_CALLBACK_COUNT, ROLE_CALLBACK_TABLE, SENTINEL_FAIL,
};
use shared::{read_word, write_word};

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7d8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826e2f8(_: u32, _: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082757a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08296680(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Log tag base / first-nonzero-callback log id.
const LOG_TAG_BASE: u32 = 0x0832E2E4;
const LOG_ID_CALLBACK_HIT: u32 = 0x06030FE2;
/// Record buffer capacity (C frame geometry, above).
const RECORD_WORDS: usize = 268;

#[no_mangle]
pub extern "C" fn aws_mce_role_scan__082966b8(
    arg: u32,
    flag: u32,
    fwd2: u32,
    fwd3: u32,
) -> u32 {
    // Written by the count callee for exactly the
    // returned count of entries; only those entries are
    // read below (the MaybeUninit obligation is
    // discharged by the count, the stage_frame_copy
    // precedent).
    let mut records = core::mem::MaybeUninit::<[u32; RECORD_WORDS]>::uninit();
    let records_ptr = records.as_mut_ptr() as *mut u32;
    // FFI call: fill the record array, mode 2.
    let count = unsafe { ext_082757a0(records_ptr as u32, 2, fwd2, fwd3) };
    let mut index: u32 = 0;
    while index != count {
        // The C reads each record word through its
        // volatile discipline; the scoped helper is the
        // same read.
        let record = read_word((records_ptr as u32) + (index << 2));
        let record_arg = record + RECORD_OFF_23;
        let mut slot: u32 = 0;
        while slot != ROLE_CALLBACK_COUNT {
            let table_word_addr = ROLE_CALLBACK_TABLE + (slot << 2);
            let callback = read_word(table_word_addr);
            // The C's indirect call through the table
            // word, with its carried registers (2 = the
            // count callee's mode argument, the callback
            // word itself, and the advanced table
            // pointer): one scoped block for the
            // transmuted call.
            let hit = unsafe {
                let f: extern "C" fn(u32, u32, u32, u32) -> u32 =
                    core::mem::transmute(callback);
                f(record_arg, 2, callback, table_word_addr + 4)
            };
            if hit != 0 {
                // FFI call: log the hit (stack arguments
                // are the scan arg and the slot, as in the
                // C's frame stores) and return it.
                unsafe {
                    ext_081fc310(LOG_TAG_BASE, LOG_ID_CALLBACK_HIT, 3, hit, arg, slot);
                }
                return hit;
            }
            slot += 1;
        }
        index += 1;
    }
    // Exit path, in the C's order: the 0x081FC7D8 result
    // is stored, then the query-struct callee runs.
    // FFI group: the two exit callees.
    let probe = unsafe { ext_081fc7d8(0, 2, fwd2, fwd3) };
    write_word(AWS_SCAN_RESULT_WORD, probe);
    // FFI call: build/send the query struct.
    let result = unsafe { ext_08296680(arg, flag, fwd2, fwd3) };
    if result != 0 {
        // FFI call: release with the nonzero stack
        // argument — full rollback, preserved (header).
        unsafe {
            ext_0826e2f8(0x40, arg + RECORD_OFF_23, 0, 0, SENTINEL_FAIL);
        }
    }
    result
}
