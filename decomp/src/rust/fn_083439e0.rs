//! S865 stock function at 0x083439e0 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0834/app_fn_083439e0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped register
//! helpers with named offsets, FFI calls in their own
//! scoped blocks, control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a setup callee fills a local cell, the
//! control register at peripheral + 1028 is sequenced
//! through bit clear/set steps, data registers are
//! programmed from the arguments, two callees run,
//! and the body spins on the control register's 0x80
//! bit before returning the result register at
//! +1036), but the peripheral program's purpose is
//! not established, so the entry keeps its fn_ name.
//!
//! Task LX (2026-12-28): the port was convicted by
//! Task LO's singleton boot as a port defect; LX
//! proved the code faithful (instruction-level
//! comparison against stock, and Task LZ's
//! differential tester reports it IDENTICAL to its C
//! counterpart on every expressible case). The boot
//! divergence was placement mechanics: the 148-byte
//! section's audited span reached 4 bytes into the
//! next census function (0x08343a70, C-semantic),
//! whose head the boot's flash-to-RAM copy carries
//! into RAM, where that function is entered during
//! boot. This restatement brings the section to
//! 144 bytes — exactly the gap to 0x08343a70 — by
//! leaving the cell uninitialised: the setup callee
//! (0x08342dd8) stores to the cell before any read
//! (its body writes the cell, then reloads it), so
//! the previous explicit zeroing was dead. The only
//! span bytes now overwritten past the stock
//! function's 140 are its own literal word at
//! +140..+144, read solely by the displaced stock
//! function itself. Gate and singleton-boot evidence
//! in RESULTS-LX.

#![no_std]

extern "C" {
    fn ext_08342dd8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08342e1c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083431e4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Peripheral register block base.
const BASE: u32 = 0xA2020000;
/// Register offsets.
const REG_OFF_548: usize = 548;
const REG_OFF_1024: usize = 1024;
const CTRL_OFF: usize = 1028;
const RESULT_OFF: usize = 1036;
/// Field mask for the data register at +1024.
const FIELD: u32 = 0x001FFFFF;

/// Volatile register read at `off` (memory-mapped
/// registers are genuinely raw).
#[inline(always)]
fn read_reg(off: usize) -> u32 {
    unsafe { core::ptr::read_volatile((BASE as *mut u8).wrapping_add(off) as *const u32) }
}

/// Volatile register store at `off`.
#[inline(always)]
fn write_reg(off: usize, value: u32) {
    unsafe { core::ptr::write_volatile((BASE as *mut u8).wrapping_add(off) as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_083439e0(mode: u32, fwd1: u32, data_word: u32, fwd3: u32) -> u32 {
    // The cell is a plain local; only its address
    // crosses the FFI boundary. The setup callee
    // stores to it before any read (its body writes
    // the cell, then reloads it), so it starts
    // uninitialised; the second callee receives the
    // value the setup callee wrote.
    let mut cell = core::mem::MaybeUninit::<u32>::uninit();
    unsafe { ext_08342dd8(cell.as_mut_ptr() as u32, fwd1, data_word, fwd3) };
    let cell = unsafe { cell.assume_init_read() };
    let word = read_reg(CTRL_OFF);
    write_reg(CTRL_OFF, word & !0x00010000);
    let word = read_reg(CTRL_OFF) | 0x01000000;
    write_reg(CTRL_OFF, word);
    let word = read_reg(CTRL_OFF);
    write_reg(CTRL_OFF, word & !0x01000000);
    write_reg(REG_OFF_548, fwd1 + (mode << 8));
    let word = read_reg(REG_OFF_1024);
    write_reg(REG_OFF_1024, (word & !FIELD) | (data_word & FIELD));
    let word = read_reg(CTRL_OFF) | 0x00010000;
    write_reg(CTRL_OFF, word);
    let ctrl_snapshot = word;
    unsafe { ext_08342e1c(cell, fwd1, data_word, ctrl_snapshot) };
    let arg = if mode == 1 || (mode.wrapping_sub(4) <= 2) { 0x64 } else { 5 };
    unsafe { ext_083431e4(arg, fwd1, data_word, ctrl_snapshot) };
    while (read_reg(CTRL_OFF) & 0x80) != 0 {}
    read_reg(RESULT_OFF)
}
