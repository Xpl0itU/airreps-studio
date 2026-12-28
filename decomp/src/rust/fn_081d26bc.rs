//! S865 stock function at 0x081d26bc — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/081d/app_fn_081d26bc.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, frame/global accesses through scoped
//! volatile helpers (the halfword at frame + 991 is
//! read unaligned, as in the C — the frame is this
//! function's own memory), each FFI call in its own
//! unsafe block, the cap as a value selection. Proof is
//! the fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the two modes are fully
//! traced (mode 0 works from the global at 0x14209AEC,
//! mode 3 from the globals at 0x14209AE8/0x14209AE4;
//! each, when its global is zero, takes a default path
//! through two callees; otherwise a record is read into
//! the frame at +968 by a callee, a scaled product of
//! the frame halfword at +991 and the global is formed
//! against a per-mode affine product, the result is
//! capped at 0x1F, the product divided by 0x3E8 is
//! stored back, and a fixed log sequence closes), but
//! the quantities' meanings are not established, so the
//! entry keeps its fn_ name. Any other mode returns the
//! mode unchanged.

#![no_std]

extern "C" {
    fn ext_081d11ec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d1588(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4bc8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4da8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308c40(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e40(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The mode globals.
const GLOBAL_MODE0: u32 = 0x14209AEC;
const GLOBAL_MODE3: u32 = 0x14209AE8;
const GLOBAL_MODE3_T: u32 = 0x14209AE4;

/// One volatile word read.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

/// One volatile word write into the frame.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

/// The frame halfword at +991 is read unaligned in the
/// C (a volatile halfword load at an odd offset); the
/// frame is this function's own memory, so the
/// unaligned form is the honest transcription.
#[inline(always)]
unsafe fn read_frame_half(addr: u32) -> u16 {
    core::ptr::read_unaligned(addr as *const u16)
}

#[no_mangle]
pub extern "C" fn fn_081d26bc(mode: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude. The frame address escapes
    // only as integer FFI arguments.
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let frame_addr = frame as u32;
    let rec = frame_addr.wrapping_add(968);

    if mode == 0 {
        unsafe { ext_08309260(0x08339318, 0x06005B3A, 0, a3) };
        let g = unsafe { read_word(GLOBAL_MODE0) };
        if g == 0 {
            unsafe { ext_081d1588(0x108, 0x1F, 8, 0) };
            let w = unsafe { ext_081d11ec(0x108, 0xFFFF, 0, 0) };
            return unsafe { ext_08309260(0x08339318, 0x06005B7D, 1, w) };
        }
        let d = unsafe { ext_081d4da8(0x122, rec.wrapping_add(0x10), 0xD, a3) };
        if d != 1 {
            return d;
        }
        unsafe { write_word(frame_addr.wrapping_add(980), 0) };
        unsafe { ext_08309e40(rec.wrapping_add(0xC), rec.wrapping_add(0x10), 0xD, a3) };
        let m = unsafe { ext_081d11ec(0x10A, 0xFF, 8, a3) };
        let hw = unsafe { read_frame_half(frame_addr.wrapping_add(991)) } as u32;
        let prod = 0x9C4u32
            .wrapping_mul(m)
            .wrapping_add(0x6D800)
            .wrapping_add(0x5D0);
        let res = unsafe { ext_081d4bc8(hw.wrapping_mul(g), prod, 8, 0x9C4) };
        let cap = if res >= 0x1F { 0x1F } else { res };
        unsafe { ext_081d1588(0x108, 0x1F, 8, cap) };
        let cell = unsafe { read_word(frame_addr.wrapping_add(980)) };
        unsafe { ext_08308c40(cell, 0x1F, 8, cap) };
        unsafe { write_word(rec, prod / 0x3E8) };
        unsafe { ext_08309260(0x08339318, 0x06005BD1, 2, g) };
        unsafe { ext_08309260(0x08339318, 0x06005C2E, d, hw) };
        unsafe { ext_08309260(0x08339318, 0x06005C72, d, cap) };
        let z = unsafe { ext_081d11ec(0x108, 0x1F, 8, cap) };
        return unsafe { ext_08309260(0x08339318, 0x06005CB9, d, z) };
    }
    if mode == 3 {
        unsafe { ext_08309260(0x08339318, 0x06005D02, 0, a3) };
        let g = unsafe { read_word(GLOBAL_MODE3) };
        if g == 0 {
            unsafe { ext_081d1588(0x194, 0x3F, 8, 0) };
            let w = unsafe { ext_081d11ec(0x194, 0xFFFF, 0, 0) };
            return unsafe { ext_08309260(0x08339318, 0x06005D46, 1, w) };
        }
        let t = unsafe { read_word(GLOBAL_MODE3_T) };
        let m = unsafe { ext_081d11ec(0x196, 0x7F, if t == 1 { 0 } else { 8 }, t) };
        let d = unsafe { ext_081d4da8(0x193, rec.wrapping_add(0x10), 0xD, t) };
        if d != 1 {
            return d;
        }
        let hw = unsafe { read_frame_half(frame_addr.wrapping_add(991)) } as u32;
        let prod = 0x2710u32
            .wrapping_mul(m)
            .wrapping_add(0x9E000)
            .wrapping_add(0xB10);
        let res = unsafe { ext_081d4bc8(hw.wrapping_mul(g), prod, 0xD, 0x2710) };
        let cap = if res >= 0x1F { 0x1F } else { res };
        unsafe { ext_081d1588(0x194, 0x3F, 8, cap) };
        unsafe { write_word(rec, prod / 0x3E8) };
        unsafe { ext_08309260(0x08339318, 0x06005D9A, 2, g) };
        unsafe { ext_08309260(0x08339318, 0x06005DF8, d, hw) };
        unsafe { ext_08309260(0x08339318, 0x06005E3D, d, cap) };
        let z = unsafe { ext_081d11ec(0x194, 0x3F, 8, cap) };
        return unsafe { ext_08309260(0x08339318, 0x06005E84, d, z) };
    }
    mode
}
