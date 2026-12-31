//! S865 stock function at 0x082827a8 — Rust port (Task IR3),
//! refactored and renamed under Task IV (name: Task IS2
//! decision for this record). Original: the Task IJ3
//! readability rewrite in
//! `src/app/0828/app_fn_082827a8.c`.
//!
//! What it does (traced from the body): the word before
//! `ptr` is a limit; when the masked limit does not
//! exceed len + extra, the first diagnostic helper fires,
//! and when len + extra reaches the (reloaded) masked
//! limit, the second fires. It then tail-calls 0x08283798
//! with (ptr + len, arg2, arg3, masked limit) and returns
//! that call's result.

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn checked_end_pointer__082827a8(ptr: u32, len: u32, _unused2: u32, extra: u32) -> u32 {
    // FFI calls and volatile loads: the unsafe boundary.
    // The word before `ptr` is reloaded for the second
    // test, as in the C.
    unsafe {
        let total = len.wrapping_add(extra);
        let limit = core::ptr::read_volatile(ptr.wrapping_sub(4) as *const u32);
        if (limit & !0xC0000000u32) <= total {
            ext_081fc2e4(0x0830F7AC, 0x06029882, 4, ptr);
        }
        let limit_again = core::ptr::read_volatile(ptr.wrapping_sub(4) as *const u32)
            & !0xC0000000u32;
        if total >= limit_again {
            ext_081fc7fc(0, 0x060DF461 + 0x45, 0x060DF461, 0x29A);
        }
        // Task OY-B: re-applied OC P1B fix (was reverted) — stock
        // ends with an unconditional tail call to 0x08283798
        // (ptr+len, a2, a3, reloaded masked limit). Task OZ P2-B
        // correction: OC's fix text dropped the conditional
        // 0x081fc7fc call above; the directed leg shows stock's
        // call is observable, so it is restored as in the C.
        return ext_08283798(ptr.wrapping_add(len), _unused2, extra,
                            limit_again);
    }
}
