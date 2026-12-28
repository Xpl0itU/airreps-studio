//! S865 stock function at 0x082d591c — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082d591c.c`.
//!
//! What it does (traced from the body; the port's original
//! name evidence): the producer helper's result is
//! saturated to 0x7FFFFFFF when its top byte is neither
//! 0x00 nor 0xFF (not a clean sign extension) or when the
//! flag byte at 0x04025B98 + 0x1082 is set, then clamped
//! to at most the limit word at 0x04026BDB, stored at
//! 0x04025B98 + 0x1043 and returned. The four arguments
//! are forwarded unchanged to the producer helper.

#![no_std]

extern "C" {
    fn ext_082d58c8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn clamp_value__082d591c(ctx0: u32, ctx1: u32, ctx2: u32, ctx3: u32) -> u32 {
    // FFI call: the unsafe boundary.
    let mut value = unsafe { ext_082d58c8(ctx0, ctx1, ctx2, ctx3) };
    let top_bits = (((value as i32) >> 24) as u32) & 0x00FFFFFF;
    if top_bits != 0 && top_bits != 0x00FFFFFF {
        value = 0x7FFFFFFF;
    }
    // The flag-byte read is volatile and the limit read
    // and result store are unaligned word accesses, all
    // as in the C: the unsafe boundary.
    unsafe {
        let flag = core::ptr::read_volatile((0x04025B98u32 + 0x1082) as *const u8) as u32;
        let limit = core::ptr::read_unaligned(0x04026BDB as *const u32);
        if flag != 0 {
            value = 0x7FFFFFFF;
        }
        if (value as i32) >= (limit as i32) {
            value = limit;
        }
        core::ptr::write_unaligned((0x04025B98u32 + 0x1043) as *mut u32, value);
    }
    value
}
