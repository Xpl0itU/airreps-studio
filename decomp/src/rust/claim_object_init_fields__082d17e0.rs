//! S865 stock function at 0x082d17e0 — Rust port (Task IR7)
//! of the Task IJ3 readability rewrite in
//! `src/app/082d/claim_object_init_fields__082d17e0.c`.
//! Written to the Task IX idiom standard v2: every
//! volatile access goes through the shared JD helpers,
//! each FFI call in its own unsafe block, control flow
//! in safe code. The argument-register bookkeeping is
//! transcribed as the C holds it: on a null first
//! argument the log callee runs and the claim callee's
//! second and third arguments are replaced by the log
//! constants, while the later callee still receives the
//! original second argument. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR7 /
//! adjudication-ir7.json).
//!
//! Understanding: full — an object is claimed from the
//! cell 0x14244C7C through a callee on the second and
//! third arguments (a null first argument first logs
//! and substitutes the constants 0x083306E3 and 0xC5
//! for them); a null claim returns 0; a set flag byte
//! at the object +8 logs with code 0xCA and the flag is
//! then set to 1; a callee's result on the object, the
//! original second argument and the third is stored as
//! a halfword at +12, the first argument as a word at
//! +16, a final callee runs, and the object +0xC is
//! returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte, write_halfword, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d1710(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083095b0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn claim_object_init_fields__082d17e0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut c1 = a1;
    let mut c2 = a2;
    if a0 == 0 {
        unsafe { ext_08267dd4(0x0832E881, 0x083306E3, 0xC5, a3) };
        c1 = 0x083306E3;
        c2 = 0xC5;
    }
    let obj = unsafe { ext_083095b0(0x14244C7C, c1, c2, a3) };
    if obj == 0 {
        return 0;
    }
    let flag = read_byte(obj + 8);
    if flag != 0 {
        unsafe { ext_08267dd4(0x0832E881, 0x083306E3, 0xCA, flag) };
    }
    write_byte(obj + 8, 1);
    let h = unsafe { ext_082d1710(obj, a1, c2, 1) };
    write_word(obj + 16, a0);
    write_halfword(obj + 12, h as u16);
    unsafe { ext_081fd344(0, 0x060CB0A1, 3, a0) };
    obj + 0xC
}
