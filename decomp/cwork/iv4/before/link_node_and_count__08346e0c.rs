//! S865 stock function at 0x08346e0c — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0834/app_fn_08346e0c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — links the node
//! at the first argument into the list owned by the
//! object the factory callee returns for the third
//! argument: the node is self-linked, spliced after
//! the object's current head, the object's counter
//! at +12 is incremented, a per-class counter in the
//! table at 0x04024B74 (indexed by the third
//! argument's low halfword, when ≤ 8) is incremented
//! and reported to the second callee, and the node's
//! fields at +16/+20 are stamped before returning
//! node + 0x18.

#![no_std]

extern "C" {
    fn ext_08345c6a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08345c7a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083661f8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Per-class counter table, indexed by class ≤ 8.
const COUNTERS: u32 = 0x04024B74;

#[no_mangle]
pub extern "C" fn link_node_and_count__08346e0c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses over the node,
    // the list object and the counter table: the
    // unsafe boundary (raw addresses of unprovable
    // extent).
    unsafe {
        let node = a0 as *mut u8;
        let obj = ext_083661f8(a2, a1, a2, a3) as *mut u8;
        let hdr = (obj as u32) + 4;
        core::ptr::write_volatile(node.add(8) as *mut u32, 0);
        core::ptr::write_volatile(node as *mut u32, a0);
        core::ptr::write_volatile(node.add(4) as *mut u32, a0);
        core::ptr::write_volatile(node.add(12) as *mut u32, hdr);
        ext_08345c6a(obj as u32, a1, a2, 0);
        let c = core::ptr::read_volatile(obj.add(12) as *const u32);
        core::ptr::write_volatile(obj.add(12) as *mut u32, c + 1);
        let head = core::ptr::read_volatile(obj.add(4) as *const u32);
        core::ptr::write_volatile(node as *mut u32, head);
        core::ptr::write_volatile(node.add(4) as *mut u32, hdr);
        core::ptr::write_volatile((head as *mut u8).add(4) as *mut u32, a0);
        let class = a2 & 0xFFFF;
        core::ptr::write_volatile(obj.add(4) as *mut u32, a0);
        let (mut c1, mut c2) = (a1, a2);
        if class <= 8 {
            let slot = (COUNTERS as *mut u8).add((class as usize) << 2) as *mut u32;
            let cnt = core::ptr::read_volatile(slot) + 1;
            core::ptr::write_volatile(slot, cnt);
            c1 = COUNTERS;
            c2 = cnt;
        }
        let merged = a2 | (a1 << 16);
        ext_08345c7a(obj as u32, c1, c2, class);
        core::ptr::write_volatile(node.add(16) as *mut u32, a3);
        core::ptr::write_volatile(node.add(20) as *mut u32, merged);
        a0 + 0x18
    }
}
