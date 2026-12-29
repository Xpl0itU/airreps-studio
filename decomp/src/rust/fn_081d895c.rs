//! S865 stock function at 0x081d895c — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/081d/app_fn_081d895c.c` (gen_band render,
//! promoted Task NC1-A). Idiom standard v2; proof
//! via fw_opt_driver_rs.py (see RESULTS-NC2A).
//!
//! Understanding: partial — refcount acquire/release
//! for the two +EAUDIO path types. A mode callee
//! maps the second argument to a path type (its
//! result is the mode). With a non-zero first
//! argument it acquires: the type's signed-halfword
//! counter (0x14209F76 for mode 1, 0x14209F78 for
//! mode 2) is incremented with sign extension; a
//! count landing on 1 logs and fires the type's
//! event (0x4B via the (0xC, 2) send for mode 1,
//! 0x4A via (0xB, 3) for mode 2), any other count
//! just logs, and 0 is returned. With a zero first
//! argument it releases: the counter is decremented
//! with sign extension; a count landing on 0 fires
//! the event through the release callee (0x4B /
//! 0x4A), a positive count logs and returns 0, and
//! a negative count logs, clamps the counter to 0
//! and returns -1. Any other mode returns -2 on
//! both paths. Log/send argument registers that the
//! render leaves implicit are tracked in the notes
//! of each arm in the body.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_halfword_wide, write_halfword_wide};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081d8924(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309710(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083095a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083098a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const COUNTER_MODE1: u32 = 0x14209F76;
const COUNTER_MODE2: u32 = 0x14209F78;
const LOG_MODULE: u32 = 0x08339318;

/// The render's sxth: sign-extend the low halfword.
#[inline(always)]
fn sxth(v: u32) -> u32 {
    ((v << 16) as i32 >> 16) as u32
}

#[no_mangle]
pub extern "C" fn fn_081d895c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mode = unsafe { ext_081d8924(a1, a1, a2, a3) };
    if a0 != 0 {
        // Acquire.
        if mode == 1 {
            let v = sxth(read_halfword_wide(COUNTER_MODE1).wrapping_add(1));
            write_halfword_wide(COUNTER_MODE1, v);
            if v == 1 {
                unsafe { ext_08309260(LOG_MODULE, 0x0600CFB8, 2, a3) };
                unsafe { ext_08309710(0xC, 2, 2, a3) };
                unsafe { ext_083095a0(0x4B, 2, 2, a3) };
            } else {
                unsafe { ext_08309260(LOG_MODULE, 0x0600CFF7, 2, a3) };
            }
            return 0;
        }
        if mode == 2 {
            let v = sxth(read_halfword_wide(COUNTER_MODE2).wrapping_add(1));
            write_halfword_wide(COUNTER_MODE2, v);
            if v == 1 {
                unsafe { ext_08309260(LOG_MODULE, 0x0600D03C, 2, a3) };
                unsafe { ext_08309710(0xB, 3, 2, a3) };
                unsafe { ext_083095a0(0x4A, 3, 2, a3) };
            } else {
                unsafe { ext_08309260(LOG_MODULE, 0x0600D07B, 2, a3) };
            }
            return 0;
        }
        return 0xFFFF_FFFE;
    }
    // Release.
    if mode == 1 {
        let v = sxth(read_halfword_wide(COUNTER_MODE1).wrapping_sub(1));
        write_halfword_wide(COUNTER_MODE1, v);
        if v == 0 {
            unsafe { ext_083098a0(0x4B, a1, mode, a3) };
            return 0;
        }
        if (v as i32) >= 0 {
            unsafe { ext_08309260(LOG_MODULE, 0x0600D10E, 2, a3) };
            return 0;
        }
        unsafe { ext_08309260(LOG_MODULE, 0x0600D0C0, mode, a3) };
        write_halfword_wide(COUNTER_MODE1, a0);
        return 0xFFFF_FFFF;
    }
    if mode == 2 {
        let v = sxth(read_halfword_wide(COUNTER_MODE2).wrapping_sub(1));
        write_halfword_wide(COUNTER_MODE2, v);
        if v == 0 {
            unsafe { ext_083098a0(0x4A, a1, mode, a3) };
            return 0;
        }
        if (v as i32) >= 0 {
            unsafe { ext_08309260(LOG_MODULE, 0x0600D1A2, mode, a3) };
            return 0;
        }
        unsafe { ext_08309260(LOG_MODULE, 0x0600D154, 1, a3) };
        write_halfword_wide(COUNTER_MODE2, a0);
        return 0xFFFF_FFFF;
    }
    0xFFFF_FFFE
}
