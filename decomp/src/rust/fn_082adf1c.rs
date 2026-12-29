//! S865 stock function at 0x082adf1c — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/082a/app_fn_082adf1c.c`. Written to the
//! Task IX idiom standard v2: the state-byte accesses
//! go through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. The render tracks the argument
//! registers across the calls; the port keeps that
//! tracking. Proof is the fw-opt adjudication of
//! this source through fw_opt_driver_rs.py (see
//! RESULTS-NC2C / adjudication-nc2c.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the log callee reports message 0x060C5F58, the
//! state byte at 0x142423EF is cleared, callee
//! 0x082ade88 runs with the log result and that state
//! address; when the first argument is 0xFF a second
//! log (0x060C5F97) and a report call to 0x08267dd4
//! follow; the tail callee 0x08309ab0 then runs with
//! the tracked registers, and when the MMIO byte at
//! 0x04025B98 reads 0xFF it is also stored to
//! 0x14208ADC; the tail callee's result is
//! returned), but the record's meaning beyond the
//! HCI audio vendor-command handler shape is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte_wide};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082ade88(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const STATE_BYTE: u32 = 0x142423EF;

#[no_mangle]
pub extern "C" fn fn_082adf1c(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    let logged = unsafe { ext_081fd344(1, 0x060C5F58, 0, a3) };
    write_byte_wide(STATE_BYTE, 0);
    unsafe { ext_082ade88(logged, 0x060C5F58, 0, STATE_BYTE) };
    let (mut t1, mut t2) = (0x060C5F58, 0);
    if a0 == 0xFF {
        unsafe { ext_081fd344(1, 0x060C5F97, 0, STATE_BYTE) };
        unsafe { ext_08267dd4(0x0832E881, 0x0832F97A, 0x114, STATE_BYTE) };
        t1 = 0x0832F97A;
        t2 = 0x114;
    }
    let res = unsafe { ext_08309ab0(a0, t1, t2, STATE_BYTE) };
    let mmio = read_byte(0x04025B98);
    if mmio == 0xFF {
        write_byte_wide(0x14208ADC, mmio);
    }
    res
}
