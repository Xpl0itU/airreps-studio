//! S865 stock function at 0x0836382c — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0836/app_fn_0836382c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully
//! traced (pulse pairs on control bits of the
//! peripheral at 0xB0010000, a 21-bit product computed
//! from the caller's byte at +22 and programmed into
//! the registers at +1328/+1332, then enable bits and
//! two flag bytes), but the peripheral program's
//! purpose is not established, so the entry keeps its
//! fn_ name.

#![no_std]

/// Peripheral register block base.
const BASE: u32 = 0xB0010000;
/// Field mask for the two programmed registers.
const FIELD: u32 = 0x001FFFFF;
/// Register byte offsets within the block.
const REG_OFF_PROGRAM_1328: u32 = 1328;
const REG_OFF_PROGRAM_1332: u32 = 1332;
const REG_OFF_CTRL_1368: u32 = 1368;
const REG_OFF_CTRL_1372: u32 = 1372;
const REG_OFF_CTRL_1416: u32 = 1416;
/// Flag byte offsets within the block.
const FLAG_OFF_1310: u32 = 1310;
const FLAG_OFF_1311: u32 = 1311;
/// Caller byte offset.
const CALLER_OFF_BYTE_22: u32 = 22;

/// One control register, addressed by byte offset.
#[inline(always)]
fn reg(off: u32) -> *mut u32 {
    (BASE as *mut u8).wrapping_add(off as usize) as *mut u32
}

/// Volatile read of one control register (the registers
/// are memory-mapped raw memory).
#[inline(always)]
fn read_reg(off: u32) -> u32 {
    unsafe { core::ptr::read_volatile(reg(off)) }
}

/// Volatile write of one control register.
#[inline(always)]
fn write_reg(off: u32, value: u32) {
    unsafe { core::ptr::write_volatile(reg(off), value) }
}

/// Set a control bit, then clear it again — the C's
/// pulse pairs, in its order.
#[inline(always)]
fn pulse(off: u32, bit: u32) {
    write_reg(off, read_reg(off) | bit);
    write_reg(off, read_reg(off) & !bit);
}

/// Set a control bit and leave it set.
#[inline(always)]
fn set_bit(off: u32, bit: u32) {
    write_reg(off, read_reg(off) | bit);
}

/// Volatile byte write into the block at a byte offset
/// (the two flag bytes).
#[inline(always)]
fn write_flag(off: u32, value: u8) {
    unsafe { core::ptr::write_volatile((BASE as *mut u8).add(off as usize), value) }
}

/// Volatile byte read at a raw address (the caller's
/// byte is raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[no_mangle]
pub extern "C" fn fn_0836382c(caller: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    pulse(REG_OFF_CTRL_1372, 0x02);
    pulse(REG_OFF_CTRL_1416, 0x20);
    pulse(REG_OFF_CTRL_1416, 0x80);
    let b = read_u8(caller.wrapping_add(CALLER_OFF_BYTE_22));
    let prod = ((b.wrapping_sub(1) & FIELD) * 0x4E2) & FIELD;
    write_reg(
        REG_OFF_PROGRAM_1328,
        (read_reg(REG_OFF_PROGRAM_1328) & !FIELD) | prod,
    );
    let v = read_reg(REG_OFF_PROGRAM_1328);
    let next = (v + 0xC8) & FIELD;
    write_reg(
        REG_OFF_PROGRAM_1332,
        (read_reg(REG_OFF_PROGRAM_1332) & !FIELD) | next,
    );
    set_bit(REG_OFF_CTRL_1416, 0x02);
    set_bit(REG_OFF_CTRL_1368, 0x02);
    set_bit(REG_OFF_CTRL_1372, 0x01);
    write_flag(FLAG_OFF_1310, 1);
    write_flag(FLAG_OFF_1311, 1);
    caller
}
