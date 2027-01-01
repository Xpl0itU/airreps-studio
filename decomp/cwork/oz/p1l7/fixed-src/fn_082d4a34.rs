//! S865 stock function at 0x082d4a34 — Rust port (Task IR6)
//! of the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082d4a34.c`. Written to the Task
//! IX idiom standard v2: scoped volatile helpers, the
//! conditional source as a value selection, the copy
//! calls in their own unsafe blocks. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (at the block's self-relative offset given by its
//! head halfword, a five-byte header is stamped —
//! 0x13, 0x1E, 0 and the low bytes of the second and
//! fourth arguments — then, when the fourth argument is
//! nonzero, a 0x10-byte chunk is copied in from the
//! third argument's record, and a further 8-byte chunk
//! when that record's flag byte at +548 is set, from
//! one of two offsets selected by its byte at +547),
//! but the block's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile halfword read (the block's head
/// offset).
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile byte write (a header byte).
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

#[no_mangle]
pub extern "C" fn fn_082d4a34(block: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let p = block.wrapping_add(unsafe { read_half(block) } as u32);
    unsafe { write_byte(p.wrapping_add(4), 0x13) };
    unsafe { write_byte(p.wrapping_add(6), 0x1E) };
    unsafe { write_byte(p.wrapping_add(7), 0) };
    unsafe { write_byte(p.wrapping_add(8), a1 as u8) };
    unsafe { write_byte(p.wrapping_add(9), a3 as u8) };
    if a3 != 0 {
        unsafe { ext_08309de0(p.wrapping_add(0xA), a2.wrapping_add(0x1D4), 0x10, a3) };
        if (unsafe { read_byte(a2.wrapping_add(548)) }) != 0 {
            let b = unsafe { read_byte(a2.wrapping_add(547)) } as u32;
            let src = if b != 0 {
                a2.wrapping_add(0x21B)
            } else {
                a2.wrapping_add(0x180)
            };
            unsafe { ext_08309de0(p.wrapping_add(0x1A), src, 8, b) };
        }
    }
    // OZ P1-L7 fix (ASM-AUDIT-P1K6 §2.2): stock's sole exit
    // tail-calls the finaliser 0x82d11a0 (r0 = a0, r1 = 6);
    // its result is the return. See the C twin.
    unsafe { ext_082d11a0(block, 6, a2, a3) }
}
