//! S865 stock function at 0x082821ec — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/0828/app_fn_082821ec.c`. Written to the Task
//! IX idiom standard v2: scoped volatile helpers, the
//! slot/value pair selected before use (the C's two
//! cases), each FFI call in its own unsafe block.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (an entry is selected from the table whose base
//! pointer sits in the fixed slot — index 2 uses the
//! +0x30 slots, other indices compute theirs — and if
//! the entry is non-null and its top-two-bits-masked
//! key is at least the limit, the call succeeds with 0;
//! otherwise, unless the fixed count byte is 4, a
//! callee runs and the selected slot is re-read and
//! re-tested, with 0x03FFFFF2 on failure), but the
//! table's meaning is not established, so the entry
//! keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_0828210c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828216c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed slot holding the table base pointer, and the
/// fixed count byte.
const TABLE_SLOT: u32 = 0x142416FC;
const COUNT_BYTE: u32 = 0x142416F8;

/// Failure code on both failing arms.
const ERR_CODE: u32 = 0x03FFFFF2;

/// One volatile word read.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

#[no_mangle]
pub extern "C" fn fn_082821ec(index: u32, key_limit: u32, a2: u32, _a3: u32) -> u32 {
    let base = unsafe { read_word(TABLE_SLOT) };
    let (sel, val);
    if index == 2 {
        sel = base.wrapping_add(0x30);
        val = unsafe { read_word(base.wrapping_add(48)) };
    } else {
        sel = base.wrapping_add((index.wrapping_add(5)) << 2);
        val = unsafe { read_word(base.wrapping_add(index << 2).wrapping_add(20)) };
    }
    if val != 0 {
        let key = (unsafe { read_word(val) }) & !0xC0000000;
        if key >= key_limit {
            return 0;
        }
    }
    let b = unsafe { read_byte(COUNT_BYTE) } as u32;
    if b == 4 {
        return unsafe { ext_0828210c(index, key_limit, a2, b) };
    }
    unsafe { ext_0828216c(index, key_limit, a2, b) };
    let w = unsafe { read_word(sel) };
    if w == 0 {
        return ERR_CODE;
    }
    let key2 = (unsafe { read_word(w) }) & !0xC0000000;
    if key2 >= key_limit {
        return 0;
    }
    ERR_CODE
}
