//! S865 stock function at 0x08262d04 — Rust port (Task
//! IR9) of the Task IJ2 readability rewrite in
//! `src/app/0826/app_fn_08262d04.c`. Written to the Task
//! IX idiom standard v2: the byte stores go through the
//! shared JD volatile helpers, each FFI call in its own
//! unsafe block, control flow in safe code. The rewrite
//! tracks the argument registers explicitly (r0v..r3v)
//! because several calls receive whatever the preceding
//! calls and loads left in them; the port keeps that
//! tracking, and the slot local whose address escapes
//! to the walker callee is re-read after every call, as
//! the C re-reads it. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR9 / adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a first callee's outcome selects the argument set;
//! a 31-step countdown phase and then a counted phase
//! each repeatedly run a walker callee over the slot,
//! logging whenever it reports nonzero; the counted
//! phase also stores the slot word, little-endian byte
//! by byte, into successive words of the first
//! argument's buffer; a final callee receives the
//! tracked registers), but the record's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_byte_wide;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081d7148(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d717c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d719c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08262d04(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's slot local: its address is passed to the
    // walker callee, which may store through it.
    let mut slot = a1;
    let slot_addr = core::ptr::addr_of_mut!(slot) as u32;
    let v = unsafe { ext_081d7148(a0, a1, a2, a3) };
    // The failure arm's tracked set; the success arm
    // replaces it wholesale below.
    let (mut r0v, mut r1v, mut r2v, mut r3v) = (v, a1, a2, a3);
    if v != 0 {
        r0v = unsafe { ext_08309260(0x08338C18, 0x060BF649, 0, a3) };
        r1v = 0x060BF649;
        r2v = 0;
    }
    let str7 = 0x060BF686;
    let mut str8 = 0x08338C18;
    let mut idx = 0x1Fu32;
    loop {
        idx = idx.wrapping_sub(1) & 0xFF;
        if idx != 0 {
            let t = unsafe { ext_081d719c(slot_addr, r1v, r2v, r3v) };
            r0v = t;
            if t != 0 {
                r0v = unsafe { ext_08309260(str8, str7, 0, r3v) };
                r1v = str7;
                r2v = 0;
            }
            continue;
        }
        let lim = (a1.wrapping_add(3) as i32) >> 2;
        let str9 = 0x060BF6C3;
        str8 = 0x08338C18;
        let mut ctr = 0u32;
        loop {
            let s5 = ((ctr << 24) as i32) >> 24;
            if s5 >= lim {
                return unsafe { ext_081d717c(r0v, r1v, r2v, r3v) };
            }
            let t = unsafe { ext_081d719c(slot_addr, r1v, r2v, r3v) };
            r0v = t;
            if t != 0 {
                r0v = unsafe { ext_08309260(str8, str9, 0, r3v) };
                r1v = str9;
                r2v = 0;
            }
            let w = slot;
            r3v = w;
            let p = a0.wrapping_add((s5 as u32) << 2);
            write_byte_wide(p, w);
            write_byte_wide(p + 1, w >> 8);
            write_byte_wide(p + 2, w >> 16);
            write_byte_wide(p + 3, w >> 24);
            ctr = ctr.wrapping_add(1);
        }
    }
}
