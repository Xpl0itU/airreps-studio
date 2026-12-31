//! S865 stock function at 0x08309870 — Rust port (Task
//! NC2-C) of the C source of record in
//! `src/app/0830/app_fn_08309870.c`. Written to the
//! Task IX idiom standard v2. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NC2C /
//! adjudication-nc2c.json).
//!
//! Understanding: partial — the record is the
//! ccni_send flash veneer: the C source of record
//! models it as returning its first argument (the
//! veneer's transfer target 0x14201E25 is loaded
//! into r12 in the render and has no effect the
//! candidate observes); the port keeps the C
//! candidate's exact shape.

#![no_std]

extern "C" {
    fn ext_14201e24(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08309870(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // Task OY-B: faithful form — transfer all four arguments to
    // the RAM-resident ccni_send at 0x14201E24 and return its
    // result, as the stock veneer does.
    unsafe { ext_14201e24(a0, a1, a2, a3) }
}
