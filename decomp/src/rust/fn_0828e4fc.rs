//! S865 stock function at 0x0828e4fc — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0828/app_fn_0828e4fc.c`. Written to the
//! Task IX idiom standard v2: the field loads and
//! stores go through the shared JD volatile helpers
//! (the render's sh_lsr is the shared arm_lsr, whose
//! carry side channel the C never reads here), each
//! FFI call in its own unsafe block, control flow in
//! safe code. The render tracks the argument
//! registers across the calls; the port keeps that
//! tracking. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-NC2C / adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a null destination or key logs message 0x060359DE
//! and returns 0x03FFFFF1; the list-search callee
//! finds the stream by key 0x19 — a miss logs
//! 0x0603599A and returns the same error; the found
//! stream's fields are copied into the destination
//! record: +41 to +10, the two nibbles of +44 into
//! +11, the +0x30 block (12 bytes) to +12 and the
//! +0x44 block (0x12 bytes) to +0x18 through the
//! copy callee 0x08309de0, the halfword at +140 to
//! +42, the top bit of +64 to +44 and +156 to +45;
//! when +41 is 1 the function returns 0x03FFFFF1,
//! otherwise a second 0x0827c944 call on the +0x60
//! block and the +137/+138 bytes copied to +56/+57
//! complete it and that call's result is returned),
//! but the fields' meanings are not established, so
//! the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsr, read_byte, read_halfword_wide, write_byte_wide, write_halfword_wide};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc33c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827a440(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827c944(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828e4fc(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    if a0 == 0 || a1 == 0 {
        unsafe { ext_081fc33c(0x0830F7CE, 0x060359DE, 0, a1) };
        return 0x03FFFFF1;
    }
    let stream = unsafe { ext_0827a440(a1, 0x19, a2, a1) };
    if stream == 0 {
        unsafe { ext_081fc33c(0x0830F7CE, 0x0603599A, 0, a1) };
        return 0x03FFFFF1;
    }
    unsafe { ext_0827c944(a0, stream, a2, a1) };
    write_byte_wide(a0 + 10, read_byte(stream + 41));
    let field_44 = read_byte(stream + 44);
    let merged_lo = (read_byte(a0 + 11) & !0x0F) | (field_44 & 0x0F);
    write_byte_wide(a0 + 11, merged_lo);
    let field_44_hi = arm_lsr(read_byte(stream + 44), 4);
    let merged_hi = (read_byte(a0 + 11) & !0xF0) | ((field_44_hi << 4) & 0xF0);
    write_byte_wide(a0 + 11, merged_hi);
    unsafe { ext_08309de0(a0 + 12, stream + 0x30, 12, field_44_hi) };
    unsafe { ext_08309de0(a0 + 0x18, stream + 0x44, 0x12, field_44_hi) };
    write_halfword_wide(a0 + 42, read_halfword_wide(stream + 140));
    write_byte_wide(a0 + 44, (read_byte(stream + 64) >> 7) & 1);
    write_byte_wide(a0 + 45, read_byte(stream + 156));
    let field_29 = read_byte(stream + 41);
    if field_29 == 1 {
        return 0x03FFFFF1;
    }
    let tail = unsafe { ext_0827c944(a0 + 0x2E, stream + 0x60, 0x12, field_29) };
    write_byte_wide(a0 + 56, read_byte(stream + 137));
    write_byte_wide(a0 + 57, read_byte(stream + 138));
    tail
}
