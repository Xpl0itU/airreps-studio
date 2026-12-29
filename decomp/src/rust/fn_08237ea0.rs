//! S865 stock function at 0x08237ea0 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0823/app_fn_08237ea0.c` (gen_band render).
//! Idiom standard v2; proof via fw_opt_driver_rs.py
//! (see RESULTS-NC2A).
//!
//! Understanding: partial — a GVOICE_RECORDER
//! open/register helper. A first argument above 3
//! returns -1 at once. Otherwise, after a lock
//! callee, it scans the first three entries of the
//! recorder device table at 0x14235738 (0x6C
//! stride) for a zero first byte: when all three
//! are present it runs the second lock callee and
//! returns -1. For the first free slot it invokes
//! the device-table callback (table at 0x083155F4,
//! 0x18 stride by the first argument; callback word
//! at +8, called with (a1+4, a1, callback, a1)) and
//! sign-extends the callback's low byte: non-zero
//! runs the second lock callee with the leftover
//! state and returns that byte. Zero initialises
//! the device entry through the zeroing callee,
//! marks it present with the type byte, registers
//! it through the third callee, invokes the entry's
//! second callback (word at +4, called with (a1+4,
//! entry+0x64, entry+0x68, a3)), stores slot+1
//! through the third argument pointer, runs the
//! second lock callee with the leftover state and
//! returns 0.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_byte_wide, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_083091e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083091b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

type Handler = extern "C" fn(u32, u32, u32, u32) -> u32;

const DEVICE_TABLE: u32 = 0x14235738;
const DEVICE_STRIDE: u32 = 0x6C;
const CALLBACK_TABLE: u32 = 0x083155F4;
const CALLBACK_STRIDE: u32 = 0x18;

#[no_mangle]
pub extern "C" fn fn_08237ea0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    if a0 > 3 {
        return 0xFFFF_FFFF;
    }
    let mut r0 = unsafe { ext_083091e0(a0, a1, a2, a3) };
    let slot: u32;
    if read_byte(DEVICE_TABLE) == 0 {
        slot = 0;
    } else if read_byte(DEVICE_TABLE + 108) == 0 {
        slot = 1;
    } else if read_byte(DEVICE_TABLE + 216) == 0 {
        slot = 2;
    } else {
        let b1 = read_byte(DEVICE_TABLE + 108);
        let b2 = read_byte(DEVICE_TABLE + 216);
        unsafe { ext_083091b0(r0, a1, b1, b2) };
        return 0xFFFF_FFFF;
    }
    let entry = CALLBACK_TABLE.wrapping_add(CALLBACK_STRIDE.wrapping_mul(a0));
    let callback = read_word(entry + 8);
    // SAFETY: the callback word is a stock function
    // pointer from the device table, the same shape
    // the C render calls through.
    let handler: Handler = unsafe { core::mem::transmute(callback) };
    r0 = handler(a1.wrapping_add(4), a1, callback, a1);
    let status = ((r0 << 24) as i32 >> 24) as u32;
    if status != 0 {
        unsafe { ext_083091b0(r0, a1, callback, a1) };
        return status;
    }
    let device = DEVICE_TABLE.wrapping_add(DEVICE_STRIDE.wrapping_mul(slot));
    unsafe { ext_082665c0(device, 0, DEVICE_STRIDE, a3) };
    write_byte_wide(device, 1);
    write_byte_wide(device + 1, a0);
    unsafe { ext_08309de0(device.wrapping_add(4), a1, 0x48, a3) };
    let callback2 = read_word(entry + 4);
    // SAFETY: as above, a stock function pointer
    // from the same device table entry.
    let handler2: Handler = unsafe { core::mem::transmute(callback2) };
    r0 = handler2(a1.wrapping_add(4), device.wrapping_add(0x64), device.wrapping_add(0x68), a3);
    write_word(a2, slot.wrapping_add(1));
    unsafe { ext_083091b0(r0, device.wrapping_add(0x64), device.wrapping_add(0x68), a2) };
    0
}
