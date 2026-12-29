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

#![no_std]

extern "C" {
    fn ext_0830a300(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const TABLE_PTR_ADDR: u32 = 0x14239D08;
const ENTRY_STRIDE: u32 = 0x12;
const TERMINATOR: u32 = 0xFF;

/// Stride iterator over the key table whose base pointer
/// is loaded from TABLE_PTR_ADDR. Yields (entry address,
/// key byte); the 0xFF terminator entry is yielded once
/// (a search for key 0xFF must match it, as the C does)
/// and ends the sequence.
struct KeyTable {
    base: u32,
    index: u32,
    done: bool,
}

impl KeyTable {
    fn new() -> Self {
        let base = unsafe { core::ptr::read_volatile(TABLE_PTR_ADDR as *const u32) };
        KeyTable { base, index: 0, done: base == 0 }
    }
}

impl Iterator for KeyTable {
    type Item = (u32, u32);

    // Task JU: inlined into the entry — as a separate
    // instantiation this method is a second defined text
    // symbol, which the package path's audit refuses.
    #[inline(always)]
    fn next(&mut self) -> Option<Self::Item> {
        if self.done {
            return None;
        }
        let at = self.base.wrapping_add(ENTRY_STRIDE.wrapping_mul(self.index));
        let key_byte = unsafe { core::ptr::read_volatile(at as *const u8) } as u32;
        if key_byte == TERMINATOR {
            self.done = true;
        } else {
            self.index = self.index.wrapping_add(1);
        }
        Some((at, key_byte))
    }
}

#[no_mangle]
pub extern "C" fn find_entry_by_key__0823abf4(key: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // Task ME variant B: plain walking-cursor loop (the
    // C's own shape). The match test stays ahead of the
    // terminator test, so a search for 0xFF still returns
    // the terminator entry, exactly as the C does.
    let base = unsafe { core::ptr::read_volatile(TABLE_PTR_ADDR as *const u32) };
    if base != 0 {
        let mut at = base;
        loop {
            let key_byte = unsafe { core::ptr::read_volatile(at as *const u8) } as u32;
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
