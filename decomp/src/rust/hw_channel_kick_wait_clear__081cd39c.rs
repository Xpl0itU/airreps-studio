//! S865 stock function at 0x081cd39c — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/081c/hw_channel_kick_wait_clear.c` (entry
//! under its Task IS name). Written to the Task IX
//! idiom standard v2: scoped volatile helpers, the poll
//! loop in safe code. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR6 / adjudication-ir6.json).
//!
//! Understanding: full — computes the channel's
//! register base from the channel index, clears two
//! registers and writes the kick value, then spins
//! while the channel's bit in the fixed status word is
//! set, writes the three completion registers and
//! returns the channel mask. The mask shift reproduces
//! the ARM register-shift semantics explicitly (a shift
//! of 32 or more yields 0), as in the standing
//! register-shift ports — a Rust shift would mask the
//! count instead and diverge.

#![no_std]

/// Fixed status block; the polled word is at +32.
const STATUS_BLOCK: u32 = 0xA2130C00;

/// One volatile word write to a channel register.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

/// One volatile word read (the status poll).
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

#[no_mangle]
pub extern "C" fn hw_channel_kick_wait_clear__081cd39c(channel: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let reg = (channel.wrapping_add(0x00A20000).wrapping_add(0x1300)) << 8;
    unsafe { write_word(reg.wrapping_add(12), 0) };
    unsafe { write_word(reg, 0) };
    unsafe { write_word(reg.wrapping_add(4), 1) };
    let shift = channel & 0xFF;
    let mask = if shift >= 32 { 0 } else { 1u32 << shift };
    while (unsafe { read_word(STATUS_BLOCK.wrapping_add(32)) } & mask) != 0 {
    }
    unsafe { write_word(reg.wrapping_add(8), 0x10) };
    unsafe { write_word(reg.wrapping_add(20), 1) };
    unsafe { write_word(reg.wrapping_add(28), 0xFFFF_FFFF) };
    mask
}
