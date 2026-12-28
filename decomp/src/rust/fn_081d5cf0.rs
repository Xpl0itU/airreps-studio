//! S865 stock function at 0x081d5cf0 — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/081d/app_fn_081d5cf0.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, frame slots and fixed addresses are
//! reached through scoped volatile helpers, each FFI
//! call in its own unsafe block. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (two callees fill a frame record; when the second
//! reports 1 and a fixed flag byte is clear, a halfword
//! from a fixed address is adjusted by the C's two arms
//! (above 0x1068: + 0x1A4, else 0x120C), a third callee's
//! result is clamped to at most 7 in the signed sense,
//! and a fourth callee is handed the assembled fields),
//! but the record's purpose is not established, so the
//! entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081d1588(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4c04(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4cd8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4d40(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4da8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed address whose bytes at +3/+4 gate and feed
/// the adjustment.
const FIXED_ADDR: u32 = 0x14209EF1;

/// One volatile word read.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

/// One volatile word write.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

/// One volatile halfword read.
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// The frame slot at +1009 is read unaligned in the C
/// (a volatile halfword load at an odd offset); the
/// frame is this function's own memory, so the
/// unaligned form is the honest transcription.
#[inline(always)]
unsafe fn read_half_unaligned(addr: u32) -> u16 {
    core::ptr::read_unaligned(addr as *const u16)
}

/// One volatile halfword write.
#[inline(always)]
unsafe fn write_half(addr: u32, value: u16) {
    core::ptr::write_volatile(addr as *mut u16, value)
}

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

#[no_mangle]
pub extern "C" fn fn_081d5cf0(_a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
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

    unsafe {
        ext_081d4cd8(0x2007, frame_addr.wrapping_add(992).wrapping_add(0xC), 4, a3)
    };
    let t = unsafe {
        ext_081d4da8(0x15B, frame_addr.wrapping_add(992).wrapping_add(0x10), 7, a3)
    };
    if t == 1 {
        let b3 = unsafe { read_byte(FIXED_ADDR.wrapping_add(3)) };
        if b3 == 0 {
            let hw = unsafe { read_half(FIXED_ADDR.wrapping_add(4)) } as u32;
            let f1 = unsafe { read_byte(frame_addr.wrapping_add(1011)) } as u32;
            let f0 = unsafe { read_half_unaligned(frame_addr.wrapping_add(1009)) } as u32;
            let v = if hw > 0x1068 {
                (hw.wrapping_add(0x1A4)) & 0xFFFF
            } else {
                0x120C
            };
            let hw2 = unsafe { read_half(frame_addr.wrapping_add(1012)) } as u32;
            unsafe { write_half(frame_addr.wrapping_add(1004), v as u16) };
            unsafe { write_word(frame_addr.wrapping_add(992), v) };
            let b14 = unsafe { read_byte(frame_addr.wrapping_add(1014)) } as u32;
            let mut u = unsafe { ext_081d4c04(f0, f1, hw2, b14) };
            if (u.wrapping_sub(7) as i32) >= 0 {
                u = 7;
            }
            unsafe { write_half(frame_addr.wrapping_add(1006), u as u16) };
            unsafe {
                ext_081d4d40(0x2007, frame_addr.wrapping_add(992).wrapping_add(0xC), 4, b14)
            };
        }
    } else {
        return t;
    }
    let hw3 = unsafe { read_half(frame_addr.wrapping_add(1006)) } as u32;
    unsafe { ext_081d1588(0x326, 7, 0xC, hw3) }
}
