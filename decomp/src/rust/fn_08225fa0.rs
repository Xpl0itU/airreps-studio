//! S865 stock function at 0x08225fa0 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0822/app_fn_08225fa0.c` (gen_band render).
//! Idiom standard v2; proof via fw_opt_driver_rs.py
//! (see RESULTS-NC2A).
//!
//! Understanding: partial — it packs a mode byte
//! from two enum arguments and, when a third
//! argument is non-zero, sends it with message id
//! 0xE0F1. When the state byte at 0x14209F7A is
//! already set it returns -1 at once. The packed
//! byte's high part comes from the first argument
//! (2 -> 0x30, 0 -> 0x10, 1 -> 0x20, else 0) and
//! its low bits from the second (2 -> |3, 0 -> |1,
//! 1 -> |2); the byte is stored at 0x14209F7B. With
//! a zero third argument it returns 0. Otherwise
//! the message callee's non-zero result leads to a
//! log call and a -1 return; a zero result returns
//! 0.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte_wide};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081e640c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const STATE_BYTE: u32 = 0x14209F7A;

#[no_mangle]
pub extern "C" fn fn_08225fa0(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    if read_byte(STATE_BYTE) != 0 {
        return 0xFFFF_FFFF;
    }
    let mut packed: u32 = if a0 == 2 {
        0x30
    } else if a0 == 0 {
        0x10
    } else if a0 == 1 {
        0x20
    } else {
        0
    };
    if a1 == 2 {
        packed |= 3;
    } else if a1 == 0 {
        packed |= 1;
    } else if a1 == 1 {
        packed |= 2;
    }
    write_byte_wide(STATE_BYTE + 1, packed);
    if a2 == 0 {
        return 0;
    }
    let sent = unsafe { ext_081e640c(0xE0F1, STATE_BYTE, 5, packed) };
    if sent == 0 {
        return 0;
    }
    unsafe { ext_08309260(0x08338908, 0x0608A16D, 0, packed) };
    0xFFFF_FFFF
}
