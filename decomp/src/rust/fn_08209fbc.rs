//! S865 stock function at 0x08209fbc — Rust port (Task IR)
//! of the Task IJ readability rewrite in
//! `src/app/0820/app_fn_08209fbc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json). Rewritten to idiom
//! standard v2 under Task IV4: every raw access goes
//! through a scoped helper and every FFI call sits in
//! its own scoped block, so no unsafe block in this port
//! is wider than the single operation it bounds (the
//! Task IV3 axis-2 residue for this port — 21 of its 23
//! blocks unjustified — is closed by this form).

#![no_std]

extern "C" {
    fn ext_08209388(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082096c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082096f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08209c20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c178(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c17c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c180(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fa5c8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The fixed object the body stages its tag into.
const OBJ: u32 = 0x142329B8;
/// The flag halfword cell whose low bit is inverted.
const FLAG_CELL: u32 = 0x1423298A;
/// The halfword cell at 0x142329EC + 36 whose low bit
/// gates the second early return and is set at the end.
const BIT_CELL: u32 = 0x142329EC + 36;
/// The handler word staged into the object.
const HANDLER: u32 = 0x08209F6D;

/// Volatile halfword read at a raw address (the fixed
/// cells, read through the C's volatile discipline).
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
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

#[no_mangle]
pub extern "C" fn fn_08209fbc(tag: u32, fwd1: u32, fwd2: u32, ctx: u32) -> u32 {
    // FFI calls: each is its own scoped block.
    let v = unsafe { ext_0820c178(tag, fwd1, fwd2, ctx) };
    let v = unsafe { ext_081fa5c8(v, fwd1, fwd2, ctx) };
    if v == 1 {
        let r = unsafe { ext_08309260(0x08338CA4, 0x0606C9DF, 0, ctx) };
        unsafe { ext_0820c17c(r, 0x0606C9DF, 0, ctx) };
        return v;
    }
    let bit = read_u16(BIT_CELL) & 1;
    if bit != 0 {
        let r = unsafe { ext_08309260(0x08338CA4, 0x0606CA38, 0, ctx) };
        unsafe { ext_0820c17c(r, 0x0606CA38, 0, ctx) };
        return 2;
    }
    let t = unsafe { ext_0820c180(OBJ, bit, 8, ctx) };
    write_u32(OBJ.wrapping_add(4), HANDLER);
    write_u8(OBJ.wrapping_add(2), tag as u8);
    let t2 = unsafe { ext_08209c20(t, bit, 8, HANDLER) };
    let mut flag: u32;
    let mut x3: u32 = HANDLER;
    if t2 != 0 {
        flag = (read_u16(FLAG_CELL) ^ 1) & 1;
        x3 = FLAG_CELL;
    } else {
        let t3 = unsafe { ext_08209388(t2, bit, 8, HANDLER) };
        flag = t3;
        if t3 != 0 {
            flag = (read_u16(FLAG_CELL) ^ 1) & 1;
            x3 = FLAG_CELL;
        } else {
            unsafe { ext_082096c0(t3, bit, 8, HANDLER) };
        }
    }
    unsafe { ext_082096f4(tag, bit, 8, x3) };
    let b = read_u8(OBJ.wrapping_add(1));
    let mut last: u32 = 1;
    if b != 0 {
        write_u8(OBJ, 1);
        last = 0;
    }
    if flag != 0 && last != 0 {
        let r = unsafe { ext_08309260(0x08338CA4, 0x0606CA80, 0, last) };
        unsafe { ext_0820c17c(r, 0x0606CA80, 0, last) };
        return 0;
    }
    let h = read_u16(BIT_CELL);
    let hv = h | 1;
    write_u16(BIT_CELL, hv as u16);
    let r = unsafe { ext_08309260(0x08338CA4, 0x0606CAC7, 0, hv) };
    unsafe { ext_0820c17c(r, 0x0606CAC7, 0, hv) };
    0xB
}
