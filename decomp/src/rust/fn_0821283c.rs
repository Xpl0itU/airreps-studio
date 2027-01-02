//! S865 stock function at 0x0821283c — Rust port (Task
//! IR8) of the Task IJ3 readability rewrite in
//! `src/app/0821/app_fn_0821283c.c`. Written to the Task
//! IX idiom standard v2: the record's fields are read
//! through the shared JD volatile helpers, the two
//! shift results are formed and sign-tested in safe
//! code in the rewrite's own plain-shift form (they are
//! compared on their sign bit only and passed on to the
//! callee), the FFI calls in their own unsafe blocks.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! record found by the mask lookup is returned at once
//! unless its +14 halfword's low bit and its +16 byte's
//! bit 5 are both set, in which case a report callee
//! runs with the two shifted values and the record's +4
//! word is returned), but the fields' meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0820e4b2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082124a4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08288c94(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0821283c(_a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let p = unsafe { ext_082124a4(0xA00, a1, a2, a3) };
    if p == 0 {
        return 0;
    }
    let h = read_halfword_wide(p + 14);
    let sh1 = h << 31;
    if (sh1 as i32) >= 0 {
        return p;
    }
    let b = read_byte(p + 16);
    let sh2 = b << 26;
    if (sh2 as i32) >= 0 {
        return p;
    }
    let w = read_word(p + 4);
    // Task OI: stock tail-branches to 0x08288c94 with
    // (w, 0x08310E46, zero-extended report result, sh2);
    // the port returned w. See the C twin.
    let ret = unsafe { ext_0820e4b2(0x08310E46, a1, sh1, sh2) };
    unsafe { ext_08288c94(w, 0x08310E46, ret & 0xFFFF, sh2) }
}
