//! S865 stock function at 0x082d0d90 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082d0d90.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (the dispatch callee behind fn_0829fe1c's validation: a
//! zero first argument raises a callee first and execution
//! continues into the reads at the first argument, exactly
//! as the C renders it; a global counter at 0x14242FCC is
//! incremented and stamped with the second argument into
//! the tail of the length-prefixed buffer at the third
//! argument, then the byte at the first argument selects
//! the handler offsets +0x324/+0x334, +0x19C, +0x190 or a
//! log call), but what the message types mean is not
//! established, so the entry keeps its fn_ name. Returns
//! the first argument.

#![no_std]

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0830(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cc082(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083090a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Global counter cell.
const CNT: u32 = 0x14242FCC;
/// Object offsets of the handler slots (mechanical).
const HANDLER_OFF_0X324: u32 = 0x324;
const HANDLER_OFF_0X334: u32 = 0x334;
const HANDLER_OFF_0X19C: u32 = 0x19C;
const HANDLER_OFF_0X190: u32 = 0x190;
/// Offset of the second selector byte in the object.
const BYTE_OFF_5: u32 = 5;

/// Volatile halfword read at a raw address (the caller
/// buffer and object are raw memory; the null case is
/// read through, as in the C).
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn fn_082d0d90(object: u32, stamp: u32, buffer: u32, fwd3: u32) -> u32 {
    if object == 0 {
        unsafe { ext_08309150(buffer, stamp, buffer, fwd3) };
    }
    let counter = read_u16(CNT);
    write_u16(CNT, counter.wrapping_add(1) as u16);
    let end = buffer.wrapping_add(read_u16(buffer));
    write_u8(end.wrapping_sub(7), stamp as u8);
    write_u16(end.wrapping_sub(6), counter as u16);
    let selector = read_u8(object);
    if selector == 0 {
        let byte_at_5 = read_u8(object.wrapping_add(BYTE_OFF_5));
        if byte_at_5 == 0 {
            unsafe { ext_082cc082(buffer, object.wrapping_add(HANDLER_OFF_0X324), counter, byte_at_5) };
        }
        unsafe { ext_083090a0(object.wrapping_add(HANDLER_OFF_0X334), buffer, counter, byte_at_5) };
        // OZ P1-L6 fix (ASM-AUDIT-P1K5 §2.1): stock exits
        // every path by tail call to 0x82d0830 with r0 =
        // object, r1 = buffer, r2 = counter, r3 = the last
        // selector byte; the port returned object.
        return unsafe { ext_082d0830(object, buffer, counter, byte_at_5) };
    }
    if selector == 1 {
        // The buffer end is recomputed, as in the C.
        let end_again = buffer.wrapping_add(read_u16(buffer));
        let byte_at_minus_8 = read_u8(end_again.wrapping_sub(8));
        if byte_at_minus_8 == 6 {
            let byte_at_minus_2 = read_u8(end_again.wrapping_sub(2));
            if byte_at_minus_2 != 0 {
                unsafe { ext_08267dd4(0x0832E881, 0x083306B4, 0x779, byte_at_minus_2) };
            }
            unsafe { ext_083090a0(object.wrapping_add(HANDLER_OFF_0X19C), buffer, counter, byte_at_minus_2) };
            // On this subpath stock's 0x83090a0 call
            // itself reuses the log call's r2 (0x779, no
            // reload before the call), so r2 = 0x779 at
            // the tail, not counter.
            return unsafe { ext_082d0830(object, buffer, 0x779, byte_at_minus_2) };
        }
        unsafe { ext_083090a0(object.wrapping_add(HANDLER_OFF_0X190), buffer, counter, byte_at_minus_8) };
        return unsafe { ext_082d0830(object, buffer, counter, byte_at_minus_8) };
    }
    unsafe { ext_08267dd4(0x0832E881, 0x083306B4, 0x781, selector) };
    // Log path: r1 = the log call's pool argument and
    // r2 = 0x781 survive the modelled call, as in stock.
    unsafe { ext_082d0830(object, 0x083306B4, 0x781, selector) }
}
