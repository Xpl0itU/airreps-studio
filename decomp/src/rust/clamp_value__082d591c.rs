//! S865 stock function at 0x082d591c — Rust port (Task IR2)
//! of the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082d591c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).
//!
//! Name evidence: the callee's result is saturated to
//! 0x7FFFFFFF when its top byte is neither 0x00 nor 0xFF
//! or when the flag byte at 0x04025B98 + 0x1082 is set,
//! then clamped to at most the limit word stored at
//! 0x04026BDB, stored at 0x04025B98 + 0x1043 and
//! returned.

#![no_std]

extern "C" {
    fn ext_082d58c8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn clamp_value__082d591c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The limit read at 0x04026BDB and the result store
    // at 0x04025B98 + 0x1043 are unaligned word accesses
    // in the C and use the unaligned helpers, as in the
    // Task IR ports; the flag-byte read is volatile.
    unsafe {
        let mut v = ext_082d58c8(a0, a1, a2, a3);
        let m = (((v as i32) >> 24) as u32) & 0x00FFFFFF;
        if m != 0 && m != 0x00FFFFFF {
            v = 0x7FFFFFFF;
        }
        let b = core::ptr::read_volatile((0x04025B98u32 + 0x1082) as *const u8) as u32;
        let w = core::ptr::read_unaligned(0x04026BDB as *const u32);
        if b != 0 {
            v = 0x7FFFFFFF;
        }
        if (v as i32) >= (w as i32) {
            v = w;
        }
        core::ptr::write_unaligned((0x04025B98u32 + 0x1043) as *mut u32, v);
        v
    }
}
