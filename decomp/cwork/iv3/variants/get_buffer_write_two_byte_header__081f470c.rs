//! S865 stock function at 0x081f470c — Rust port (Task IR3),
//! refactored and renamed under Task IV (name: Task IS2
//! decision for this record; sibling of 0x081f4618).
//! Original: the Task IJ3 readability rewrite in
//! `src/app/081f/app_fn_081f470c.c`. Rewritten to idiom
//! standard v2 under Task IV3 (scoped volatile helpers,
//! control flow in safe code).
//!
//! What it does (traced from the body): obtains a buffer
//! from the getter helper keyed by `second_byte`, returns
//! 1 if none, writes the two header bytes (first at +0,
//! second at +1), reports through the trace helper, and
//! submits the buffer (request 0x1A); on a non-zero submit
//! result it hands the buffer to the release helper and
//! returns that result, else returns 0. `first_byte` is
//! also passed as the last argument to the trace, submit
//! and release helpers; `ctx2`/`ctx3` reach only the
//! getter.

#![no_std]

extern "C" {
    fn ext_081ed0f0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ed10c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f45ac(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The second header byte lives at buffer + 1.
const HEADER_BYTE_1: u32 = 1;

/// Volatile byte store at a raw address (the obtained
/// buffer is a raw address of unprovable extent).
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn get_buffer_write_two_byte_header__081f470c(
    first_byte: u32,
    second_byte: u32,
    ctx2: u32,
    ctx3: u32,
) -> u32 {
    let buf = unsafe { ext_081ed0f0(2, second_byte, ctx2, ctx3) };
    if buf == 0 {
        return 1;
    }
    write_u8(buf, first_byte as u8);
    write_u8(buf.wrapping_add(HEADER_BYTE_1), second_byte as u8);
    unsafe { ext_08309260(0x083393DC, 0x06024892, 4, first_byte) };
    let sent = unsafe { ext_081f45ac(0x1A, buf, 4, first_byte) };
    if sent == 0 {
        return 0;
    }
    unsafe { ext_081ed10c(buf, buf, 4, first_byte) };
    sent
}
