//! S865 stock function at 0x0833a06c — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/0833/app_fn_0833a06c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped register
//! helpers, the frame zeroing as one scoped block, FFI
//! calls in their own scoped blocks).

#![no_std]

extern "C" {
    fn ext_0833fcf0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833fd30(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833fd60(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833ffb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08340010(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The register the body sequences.
const REG: u32 = 0xA0070000;
/// Fixed cells: the one-shot flag, the two zeroed words,
/// the second flag.
const FLAG_CELL: u32 = 0x04249350;
const ZERO_CELL_A: u32 = 0x0402452C;
const ZERO_CELL_B: u32 = 0x04024530;
const FLAG2_CELL: u32 = 0x142096B5;
/// Frame offsets of the staged entry arguments.
const STAGE_WORD_OFF_1008: usize = 1008;
const STAGE_WORD_OFF_1012: usize = 1012;

/// Volatile read of the register.
#[inline(always)]
fn read_reg() -> u32 {
    unsafe { core::ptr::read_volatile(REG as *const u32) }
}

/// Volatile store to the register.
#[inline(always)]
fn write_reg(value: u32) {
    unsafe { core::ptr::write_volatile(REG as *mut u32, value) }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Plain word store into the frame at `off` (the entry
/// saves are plain in the C).
#[inline(always)]
fn frame_write_plain_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write(bp.add(off) as *mut u32, value) }
}

/// Plain word read from the frame at `off`.
#[inline(always)]
fn frame_read_plain_u32(bp: *mut u8, off: usize) -> u32 {
    unsafe { core::ptr::read(bp.add(off) as *const u32) }
}

#[no_mangle]
pub extern "C" fn fn_0833a06c(staged0: u32, staged1: u32, fwd2: u32, fwd3: u32) -> u32 {
    // The C's 2048-byte frame; the entry saves of the
    // first two arguments at frame + 1008/+1012 are plain
    // in the C (callees receive those addresses) and plain
    // here.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = bp as u32;
    frame_write_plain_u32(bp, STAGE_WORD_OFF_1008, staged0);
    frame_write_plain_u32(bp, STAGE_WORD_OFF_1012, staged1);
    let mut result = unsafe { ext_0833ffb0(0x12, staged1, fwd2, fwd3) };
    let first_read = read_reg();
    let second_read = read_reg();
    let mut shifted = second_read << 0x11;
    if second_read & 0x4000 != 0 {
        let mut reg_value = read_reg();
        write_reg(reg_value | 0x8000);
        reg_value = read_reg();
        write_reg(reg_value & !0x8000);
        shifted = reg_value & !0x8000;
    }
    if first_read & 0x700000 != 0 {
        unsafe { ext_0833fd30(frame_addr.wrapping_add(STAGE_WORD_OFF_1012 as u32), first_read, shifted, REG) };
        let mut count = 0xBu32;
        loop {
            count = count.wrapping_sub(1);
            if count == 0 {
                break;
            }
            let reg_value = read_reg();
            write_reg(reg_value | 0xE0000);
        }
        let mut count = 0xBu32;
        loop {
            count = count.wrapping_sub(1);
            if count == 0 {
                break;
            }
            let reg_value = read_reg();
            write_reg(reg_value & !0xE0000);
        }
        result = unsafe {
            ext_08340010(
                frame_read_plain_u32(bp, STAGE_WORD_OFF_1012),
                first_read,
                0,
                REG,
            )
        };
        let flag_byte = read_u8(FLAG_CELL);
        if flag_byte == 0 {
            write_u8(FLAG_CELL, 1);
            write_u32(ZERO_CELL_A, 0);
            write_u32(ZERO_CELL_B, 0);
            result = unsafe { ext_0833fd60(1, ZERO_CELL_A, flag_byte, ZERO_CELL_B) };
        }
    }
    {
        let mut reg_value = read_reg();
        write_reg(reg_value | 0x100);
        reg_value = read_reg();
        write_reg(reg_value & !0x100);
        shifted = reg_value & !0x100;
    }
    result = unsafe { ext_0833fcf0(0x12, first_read, shifted, REG) };
    let flag1 = read_u8(FLAG_CELL);
    if flag1 != 0 {
        let flag2 = read_u8(FLAG2_CELL);
        if flag2 != 0 {
            result = unsafe {
                ext_0833fd60(
                    1,
                    frame_addr.wrapping_add(STAGE_WORD_OFF_1008 as u32),
                    shifted,
                    flag2,
                )
            };
        }
    }
    result
}
