//! S865 stock function at 0x081ec024 — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/081e/list_find_node_by_probe.c` (entry under
//! its Task IT clean name). Written to the Task IX idiom
//! standard v2: scoped volatile helpers, control flow in
//! safe code, the probe call in its own unsafe block.
//! IR5's ungated transcription of this record was gated
//! as found first (exact hold, RESULTS-IR6 §2); this v2
//! restatement is the shipped form and was gated on its
//! own run. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: full — walks the singly linked list
//! whose head pointer sits at list + 32 (next pointer at
//! node + 0, probe field at node + 4) and returns the
//! first node the probe callee accepts (returns 0 for),
//! or 0 when the list ends or a guard fails.

#![no_std]

extern "C" {
    fn ext_081cb170(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile word read from caller memory — the list
/// nodes are caller-owned and their extent is the
/// caller's contract, as in the C.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

#[no_mangle]
pub extern "C" fn list_find_node_by_probe__081ec024(list: u32, probe_arg: u32, a2: u32, a3: u32) -> u32 {
    if list == 0 {
        return 0;
    }
    let mut node = unsafe { read_word(list.wrapping_add(32)) };
    if node == 0 || probe_arg == 0 {
        return 0;
    }
    loop {
        if node == 0 {
            return 0;
        }
        let probe_field = unsafe { read_word(node.wrapping_add(4)) };
        let verdict = unsafe { ext_081cb170(probe_arg, probe_field, a2, a3) };
        if verdict == 0 {
            return node;
        }
        node = unsafe { read_word(node) };
    }
}
