//! S865 stock function at 0x081ec024 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/081e/list_find_node_by_probe__081ec024.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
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

#[no_mangle]
pub extern "C" fn list_find_node_by_probe__081ec024(list: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI call and volatile reads of the caller-supplied
    // list: the unsafe boundary.
    unsafe {
        if list == 0 {
            return 0;
        }
        let mut node = core::ptr::read_volatile(list.wrapping_add(32) as *const u32);
        if node == 0 || a1 == 0 {
            return 0;
        }
        loop {
            if node == 0 {
                return 0;
            }
            let v = ext_081cb170(
                a1,
                core::ptr::read_volatile(node.wrapping_add(4) as *const u32),
                a2,
                a3,
            );
            if v == 0 {
                return node;
            }
            node = core::ptr::read_volatile(node as *const u32);
        }
    }
}
