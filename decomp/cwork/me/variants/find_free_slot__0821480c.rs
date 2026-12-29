//! S865 stock function at 0x0821480c — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/0821/app_fn_0821480c.c`, restated to the
//! Task IX idiom standard v2: the three open-coded flag
//! probes become one loop over the proven offset set,
//! carrying the last probed byte to the miss path exactly
//! as the C does. Behaviour transcribed statement by
//! statement from the shipped port; proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IX /
//! adjudication-ix.json).
//!
//! Task ME (2026-12-29): the probes are unrolled again —
//! LB snapshot 2 measured the loop form at 2.3882x the C
//! leg (emulator counts), the cost concentrated on the
//! dominant miss path (126 of 131 cases), where the loop
//! re-derived the stride multiply and bookkeeping per
//! probe. The unrolled form (the C's own shape) reads
//! the same bytes in the same order; measured after the
//! fix: 1.5932x (RESULTS-ME).

#![no_std]

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const TABLE_BASE: u32 = 0x142330B8;
const SLOT_STRIDE: u32 = 0x14;
// The three flag bytes sit one slot stride apart from
// +16 (Task JU: computed arithmetically — a materialised
// offset table landed in .rodata, which the package
// path refuses).

#[inline(always)]
fn read_flag(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[no_mangle]
pub extern "C" fn find_free_slot__0821480c(a0: u32, a1: u32, ctx: u32, _a3: u32) -> u32 {
    // Task ME: the three probes unrolled — the IX loop
    // form re-derived the stride multiply and loop
    // bookkeeping per probe on the dominant miss path;
    // the unrolled form reads the same three flag bytes
    // in the same order and carries the third to the
    // miss path, exactly as the loop did.
    if read_flag(TABLE_BASE + 16) == 0 {
        return TABLE_BASE;
    }
    if read_flag(TABLE_BASE + 16 + SLOT_STRIDE) == 0 {
        return TABLE_BASE.wrapping_add(SLOT_STRIDE);
    }
    let last_flag = read_flag(TABLE_BASE + 16 + 2 * SLOT_STRIDE);
    if last_flag == 0 {
        return TABLE_BASE.wrapping_add(2 * SLOT_STRIDE);
    }
    unsafe {
        ext_08309260(0x08337F68, 0x0609EFCB, a1, a0 | (ctx << 8) | (last_flag << 16));
    }
    0
}
