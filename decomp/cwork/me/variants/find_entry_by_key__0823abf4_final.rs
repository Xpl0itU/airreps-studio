//! S865 stock function at 0x0823abf4 — Rust port (Task IR)
//! of the Task IJ readability rewrite in
//! `src/data/0823/data_fn_0823abf4.c`, restated to the
//! Task IX idiom standard v2: the open-coded table walk
//! becomes a small stride `Iterator` over the terminator-
//! driven table (the extent is unprovable, so no slice is
//! formed) and the search is the iterator's `find`.
//! Behaviour transcribed statement by statement from the
//! shipped port; proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IX /
//! adjudication-ix.json).
//!
//! Task ME (2026-12-29): the walk is a plain
//! walking-cursor loop again — the C's own shape. LB
//! snapshot 2 measured the stride-iterator form at
//! 1.8571x the C leg's executed instructions (emulator
//! counts): the iterator re-derived base + stride*index
//! and lowered its done flag through a clz sequence on
//! every step of a walk that runs to thousands of
//! entries (~13 insns/step vs the C's ~7). The cursor
//! loop measures 0.8574x on the same case keys. This is
//! a deliberate, measured deviation from the v2
//! stride-iterator catalogue row (whose Tier-A demo was
//! this record), taken under the maintainer's
//! optimisation remit and recorded in RESULTS-ME; the
//! match test stays ahead of the terminator test, so a
//! search for 0xFF still returns the terminator entry,
//! exactly as the C does.

#![no_std]

extern "C" {
    fn ext_0830a300(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const TABLE_PTR_ADDR: u32 = 0x14239D08;
const ENTRY_STRIDE: u32 = 0x12;
const TERMINATOR: u32 = 0xFF;

/// Volatile byte read at a raw address (the table's
/// extent is unprovable, so no slice is formed).
#[inline(always)]
fn read_key_byte(addr: u32) -> u32 {
    (unsafe { core::ptr::read_volatile(addr as *const u8) }) as u32
}

#[no_mangle]
pub extern "C" fn find_entry_by_key__0823abf4(key: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let base = unsafe { core::ptr::read_volatile(TABLE_PTR_ADDR as *const u32) };
    if base != 0 {
        let mut at = base;
        loop {
            let key_byte = read_key_byte(at);
            if key_byte == key {
                return at;
            }
            if key_byte == TERMINATOR {
                break;
            }
            at = at.wrapping_add(ENTRY_STRIDE);
        }
    }
    unsafe {
        ext_0830a300(0x083392C4, 0x0609CF30, 1, key);
    }
    0
}
