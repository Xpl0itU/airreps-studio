//! S865 stock function at 0x082221b4 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0822/app_fn_082221b4.c` (gen_band render).
//! Idiom standard v2; proof via fw_opt_driver_rs.py
//! (see RESULTS-NC2A).
//!
//! Understanding: partial — the named-user
//! allocator for mic users. After a first callee
//! (arguments passed through), it walks up to six
//! 0x14-stride probes inside the first argument's
//! 0x78-byte entry of the table at 0x14234DF8: a
//! probe whose halfword at +4 is odd is skipped;
//! the first even probe is claimed — the halfword
//! gains bit 0, the first argument is stored as a
//! byte at +7 and the second argument as a word at
//! +8 of the probe address. A second callee then
//! runs with the register state the walk left, a
//! log call reports the probe count, and the probe
//! address (0 when all six were odd) is returned.
//! The walk is transcribed in the render's register
//! shape because the second callee's arguments are
//! exactly that leftover state.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsl, read_halfword_wide, write_byte_wide, write_halfword_wide, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082225e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08222658(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const TABLE: u32 = 0x14234DF8;
const ENTRY_STRIDE: u32 = 0x78;
const PROBE_STRIDE: u32 = 0x14;

#[no_mangle]
pub extern "C" fn fn_082221b4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut r0 = unsafe { ext_082225e8(a0, a1, a2, a3) };
    let mut r1: u32 = 0;
    let mut r2: u32 = 0;
    let mut r3: u32 = TABLE.wrapping_add(ENTRY_STRIDE.wrapping_mul(a0));
    let mut r4: u32 = TABLE;
    let mut r6: u32 = 0;
    loop {
        if r6 == 6 {
            r4 = 0;
            break;
        }
        r2 = read_halfword_wide(r3 + 4);
        r1 = arm_lsl(r2, 0x1F);
        r3 = r3.wrapping_add(PROBE_STRIDE);
        if (r1 as i32) < 0 {
            r6 = r6.wrapping_add(1);
            continue;
        }
        r1 = ENTRY_STRIDE.wrapping_mul(a0);
        r3 = PROBE_STRIDE.wrapping_mul(r6).wrapping_add(r1);
        r4 = TABLE.wrapping_add(r3);
        r2 |= 1;
        write_byte_wide(r4 + 7, a0);
        write_word(r4 + 8, a1);
        write_halfword_wide(r4 + 4, r2);
        break;
    }
    r0 = unsafe { ext_08222658(r0, r1, r2, r3) };
    unsafe { ext_08309260(0x08338908, 0x06085DFF, 4, r6) };
    let _ = r0;
    r4
}
