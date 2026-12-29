//! S865 stock function at 0x082cac18 — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/082c/app_fn_082cac18.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a state machine over the byte at the first
//! argument, gated by a callee verdict: state 0 runs
//! an init callee and advances to 1; state 1 computes
//! an address from the peripheral register at
//! 0xB0010000 + 260 and the context struct, runs three
//! callees and publishes the address; state 2 runs a
//! request callee and forwards its handle; anything
//! else runs the assert-style callee), but the
//! protocol's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cab84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf614(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf654(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d261e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2d38(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2e18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Context struct pointer cell.
const CTX_CELL: u32 = 0x14242DCC;
/// Peripheral register block base; the address-base
/// register sits at +260.
const PERIPH: u32 = 0xB0010000;
const PERIPH_OFF_REG_260: u32 = 260;
/// Global byte cell cleared in state 2.
const GLOBAL_CELL: u32 = 0x142422A4;
const GLOBAL_OFF_BYTE_122: u32 = 122;
/// State object offsets (bytes): the state byte at +0,
/// the tag byte at +1, the halfword at +8, the word at
/// +12.
const OBJ_OFF_STATE: u32 = 0;
const OBJ_OFF_TAG: u32 = 1;
const OBJ_OFF_HALF_8: u32 = 8;
const OBJ_OFF_WORD_12: u32 = 12;
/// Context struct offsets (bytes): the count word at
/// +4, the word at +124, the published word at +140,
/// the base word at +176, and the state-2 cell offset
/// +0x334.
const CTX_OFF_COUNT: u32 = 4;
const CTX_OFF_HALF_124: u32 = 124;
const CTX_OFF_PUBLISHED: u32 = 140;
const CTX_OFF_BASE: u32 = 176;
const CTX_OFF_CELL_334: u32 = 0x334;
/// Frame staging offsets (bytes): the argument triple
/// at +992..+1000.
const FRAME_OFF_ARG_992: u32 = 992;
const FRAME_OFF_ARG_996: u32 = 996;
const FRAME_OFF_ARG_1000: u32 = 1000;

/// Volatile byte read at a raw address (the state
/// object, the context struct and the cells are raw
/// memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte write at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile halfword write at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile word write at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Zero the frame's first 1024 bytes, as in the C (the
/// frame is the chain's frame model; one scoped block).
#[inline(always)]
fn zero_frame(bp: *mut u8) {
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
}

/// Volatile word write into the frame at a byte offset.
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: u32, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize) as *mut u32, value) }
}

/// Volatile word read from the frame at a byte offset.
#[inline(always)]
fn frame_read_u32(bp: *mut u8, off: u32) -> u32 {
    unsafe { core::ptr::read_volatile(bp.add(off as usize) as *const u32) }
}

#[no_mangle]
pub extern "C" fn fn_082cac18(state_obj: u32, staged1: u32, fwd2: u32, fwd3: u32) -> u32 {
    // The C's 2048-byte frame: the argument triple is
    // staged at +992..+1000. The frame is part of the
    // chain's frame model, so it stays a raw buffer;
    // only the first 1024 bytes are zeroed, as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    zero_frame(bp);
    frame_write_u32(bp, FRAME_OFF_ARG_992, state_obj);
    frame_write_u32(bp, FRAME_OFF_ARG_996, staged1);
    frame_write_u32(bp, FRAME_OFF_ARG_1000, fwd2);
    let obj = state_obj;
    let ctx = read_u32(CTX_CELL);
    let count = read_u32(ctx.wrapping_add(CTX_OFF_COUNT));
    // FFI call in its own scoped block.
    if unsafe { ext_082d2d38(count, state_obj, fwd2, fwd3) } == 0 {
        return 1;
    }
    let state = read_u8(obj.wrapping_add(OBJ_OFF_STATE));
    match state {
        1 => {
            let reg = read_u32(PERIPH.wrapping_add(PERIPH_OFF_REG_260));
            let addr = (reg & !3).wrapping_add(read_u32(ctx.wrapping_add(CTX_OFF_BASE)));
            let field12 = read_u32(obj.wrapping_add(OBJ_OFF_WORD_12));
            // FFI call in its own scoped block.
            unsafe { ext_082cf614(count, state, 0x0C, field12) };
            let saved = read_u8(obj.wrapping_add(OBJ_OFF_TAG));
            frame_write_u32(bp, FRAME_OFF_ARG_996, saved);
            // FFI call in its own scoped block.
            let node = unsafe { ext_082d2e18(state_obj, saved, 0x0C, field12) };
            let staged = frame_read_u32(bp, FRAME_OFF_ARG_996);
            // FFI call in its own scoped block.
            unsafe { ext_082cab84(ctx, staged, node, field12) };
            // MS2: the first top-nibble mask is dead —
            // the final mask below clears the same bits
            // after the addition, and addition into the
            // top nibble cannot carry back down.
            let mut calc = addr;
            calc &= !1;
            calc = calc.wrapping_add(read_u16(ctx.wrapping_add(CTX_OFF_HALF_124)) << 1);
            calc &= !0xF0000000;
            write_u32(ctx.wrapping_add(CTX_OFF_PUBLISHED), calc);
            write_u8(obj.wrapping_add(OBJ_OFF_STATE), 2);
            0
        }
        2 => {
            let cell = read_u32(CTX_CELL);
            let tag = read_u8(obj.wrapping_add(OBJ_OFF_TAG)) | 0xFE;
            // FFI call in its own scoped block.
            let handle = unsafe { ext_082d261e(cell.wrapping_add(CTX_OFF_CELL_334), tag, 0x11, 4) };
            if handle == 0 {
                return 1;
            }
            write_u8(GLOBAL_CELL.wrapping_add(GLOBAL_OFF_BYTE_122), 0);
            let tag = read_u8(obj.wrapping_add(OBJ_OFF_TAG)) | 0xFE;
            // FFI call in its own scoped block.
            unsafe { ext_08309150(handle, tag, 0, GLOBAL_CELL) };
            state
        }
        0 => {
            // FFI call in its own scoped block.
            let u = unsafe { ext_082cf654(0x0C, state_obj, fwd2, fwd3) };
            write_u16(obj.wrapping_add(OBJ_OFF_HALF_8), u as u16);
            write_u8(obj.wrapping_add(OBJ_OFF_STATE), 1);
            1
        }
        _ => {
            // FFI call in its own scoped block.
            unsafe { ext_08267dd4(0x0832E881, 0x083304F9, 0x313, fwd3) };
            0
        }
    }
}
