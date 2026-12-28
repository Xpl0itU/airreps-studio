//! S865 stock function at 0x081f4618 — Rust port (Task IR3),
//! refactored and renamed under Task IV (name: Task IS2
//! decision for this record). Original: the Task IJ3
//! readability rewrite in `src/app/081f/app_fn_081f4618.c`.
//! Rewritten to idiom standard v2 under Task IV3 (scoped
//! volatile helpers, control flow in safe code).
//!
//! What it does (traced from the body): obtains a buffer
//! from the getter helper keyed by `byte_hi`, returns 1 if
//! none, writes the two header bytes (byte_lo at +0, byte_hi
//! at +1), submits the buffer through the send helper
//! (request 0x18), and on success hands it to the release
//! helper. Returns the send helper's result. `ctx2`/`ctx3`
//! are forwarded unchanged to every callee.

#![no_std]

extern "C" {
    fn ext_081ed0f0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ed10c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f45ac(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Volatile byte store at a raw address (the obtained
/// buffer is a raw address of unprovable extent).
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn get_buffer_write_two_byte_header__081f4618(
    byte_lo: u32,
    byte_hi: u32,
    ctx2: u32,
    ctx3: u32,
) -> u32 {
    let buf = unsafe { ext_081ed0f0(2, byte_hi, ctx2, ctx3) };
    if buf == 0 {
        return 1;
    }
    write_u8(buf.wrapping_add(1), byte_hi as u8);
    write_u8(buf, byte_lo as u8);
    let sent = unsafe { ext_081f45ac(0x18, buf, ctx2, ctx3) };
    if sent != 0 {
        unsafe { ext_081ed10c(buf, buf, ctx2, ctx3) };
    }
    sent
}
