//! S865 stock function at 0x081e6378 — Rust port (Task IR6)
//! of the shipped Task IE source-level variant in
//! `src/app/081e/app_fn_081e6378.c`. Written to the Task
//! IX idiom standard v2: scoped volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (when the fixed count exceeds the index, the
//! 28-byte table entry is checked field by field: when
//! its +8 word exceeds a1 and its +4 word exceeds a2,
//! the result is w4 * a1 + (a2 + the entry's head word);
//! every failing check takes the log-and-report path
//! and returns 0xDEADBEEF), but the table's meaning is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081e608c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed count slot and the 28-byte-stride table base.
const COUNT_SLOT: u32 = 0x14230358;
const TABLE_BASE: u32 = 0x14206EB4;

/// The error-path return constant.
const ERR_CODE: u32 = 0xDEADBEEF;

/// One volatile word read.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

#[no_mangle]
pub extern "C" fn fn_081e6378(index: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let g = unsafe { read_word(COUNT_SLOT) };
    if g > index {
        let base = TABLE_BASE.wrapping_add(index.wrapping_mul(28));
        let w8 = unsafe { read_word(base.wrapping_add(8)) };
        if w8 > a1 {
            let w4 = unsafe { read_word(base.wrapping_add(4)) };
            if w4 > a2 {
                let t = unsafe { read_word(base) };
                return w4.wrapping_mul(a1).wrapping_add(a2.wrapping_add(t));
            }
        }
        let r = unsafe { ext_08309e10(0x0833936C, 0x0601B608, 3, index) };
        unsafe { ext_081e608c(r, 0x0601B608, 3, index) };
        return ERR_CODE;
    }
    let r = unsafe { ext_08309e10(0x0833936C, 0x0601B5C0, 2, index) };
    unsafe { ext_081e608c(r, 0x0601B5C0, 2, index) };
    ERR_CODE
}
