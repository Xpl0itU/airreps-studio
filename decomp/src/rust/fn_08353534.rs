//! S865 stock function at 0x08353534 — Rust port (Task IR6)
//! of the Task IJ2 readability rewrite in
//! `src/app/0835/app_fn_08353534.c`. Written to the Task
//! IX idiom standard v2: scoped volatile helpers per
//! width, control flow in safe code, each FFI call in
//! its own unsafe block, the fixed state blocks as named
//! constants. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a 16-bit delta between a callee result and a counter
//! word is accumulated into the state block at +126 and
//! reported onward; when a selector halfword is set, a
//! masked register value is recomposed from the block's
//! fields and a second callee's result, and stored at
//! +168; three trailing stores close the update), but
//! the wider purpose is not established, so the entry
//! keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_0834773c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834b484(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e52c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The two fixed state blocks and the counter/register
/// blocks this record touches.
const STATE_B: u32 = 0x04025B98;
const STATE_C: u32 = 0x0402445C;
const COUNTER_BLOCK: u32 = 0x14245CB0;
const REG_BLOCK: u32 = 0xB0010000;

/// One volatile halfword read from a fixed state
/// block.
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile halfword write.
#[inline(always)]
unsafe fn write_half(addr: u32, value: u16) {
    core::ptr::write_volatile(addr as *mut u16, value)
}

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

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile byte write.
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

#[no_mangle]
pub extern "C" fn fn_08353534(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut sel = unsafe { read_half(STATE_B.wrapping_add(174)) } as u32;
    if sel == 0 {
        sel = unsafe { read_half(STATE_B.wrapping_add(176)) } as u32;
    }
    let v = unsafe { ext_0835e52c(a0, a1, a2, a3) };
    let w = unsafe { read_word(COUNTER_BLOCK.wrapping_add(4)) };
    let d = v.wrapping_sub(w) & 0xFFFF;
    let f126 = (unsafe { read_half(STATE_B.wrapping_add(126)) } as u32).wrapping_add(d);
    unsafe { write_half(STATE_B.wrapping_add(126), f126 as u16) };
    let mut r0v = unsafe { ext_0834b484(0x0A, d, a2, f126) };
    if sel != 0 {
        let reg = unsafe { read_word(REG_BLOCK.wrapping_add(260)) };
        let f178 = unsafe { read_half(STATE_B.wrapping_add(178)) } as u32;
        let reg = (reg & !0xF0000000) & !3;
        let mut out = reg;
        if f178 != sel {
            let b32 = unsafe { read_byte(STATE_C.wrapping_add(32)) } as u32;
            if b32 != 0 {
                let f180 = unsafe { read_half(STATE_B.wrapping_add(180)) } as u32;
                let lim = if f180 >= 0x800 { 0x3FF } else { 0x7F };
                let u = unsafe { ext_0834773c(r0v, d, a2, f180) };
                r0v = u;
                let m = ((lim & u) << 1) & !3;
                out = m.wrapping_add(reg) & !0xF0000000;
            }
        }
        unsafe { write_word(STATE_B.wrapping_add(168), out) };
    }
    unsafe { write_byte(STATE_B.wrapping_add(92), 1) };
    unsafe { write_word(STATE_C.wrapping_add(28), 0xFF) };
    unsafe { write_word(STATE_C.wrapping_add(20), 0) };
    r0v
}
