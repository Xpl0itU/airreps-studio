//! S865 stock function at 0x08236fe4 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0823/app_fn_08236fe4.c` (gen_band render).
//! Idiom standard v2; proof via fw_opt_driver_rs.py
//! (see RESULTS-NC2A).
//!
//! Understanding: partial — the validated sibling of
//! the stream-registry registrar: after the lock
//! callee and the count check (count byte at
//! 0x1423557A, above 6 logs and returns -1), it
//! validates the config struct pointed to by the
//! fourth argument — type word 0x100/0x108 (bit 3
//! masked) or 0x105/0x106, buffer-size word
//! 0x10/0x20/0x40, and for type 0x108 a byte at +8
//! of at most 3 — logging and returning -1 on any
//! failure. It then takes an allocator slot; a
//! negative slot logs and is returned. A
//! non-negative slot claims the first registry
//! entry (0x14235584, 0x24 stride) whose byte at
//! +32 is zero, copying the config fields in (with
//! the 0x108 and non-0x108 arms writing different
//! +4/+12/+16/+20 values, the non-0x108 arm using
//! 0xDEADDEAD), stores the caller's first two
//! arguments at +24/+28, marks +32, bumps the
//! count, unlocks and returns the slot. Several
//! callee argument sets are the render's leftover
//! register state, so the port tracks those
//! registers explicitly.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_byte_wide, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08236e94(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08236f04(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08226cd8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const COUNT_BYTE: u32 = 0x1423557A;
const REGISTRY: u32 = 0x14235584;
const ENTRY_STRIDE: u32 = 0x24;

#[no_mangle]
pub extern "C" fn fn_08236fe4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    unsafe { ext_08236e94(a0, a1, a2, a3) };
    let count = read_byte(COUNT_BYTE);
    if count > 6 {
        let logged = unsafe { ext_08309e10(0x0833944C, 0x06099E05, 1, 7) };
        unsafe { ext_08236f04(logged, 0x06099E05, 1, 7) };
        return 0xFFFF_FFFF;
    }
    let cfg = a3;
    let w0 = read_word(cfg);
    let w1 = read_word(cfg + 4);
    // Leftover register pair entering the allocator
    // call, per validation path (see header).
    let mut left2: u32;
    let type_ok = if (w0 & !8) == 0x100 {
        left2 = 0x100;
        true
    } else {
        left2 = w0.wrapping_sub(0x105);
        left2 <= 1
    };
    let mut valid = false;
    if type_ok {
        if w1 == 0x10 || w1 == 0x20 || w1 == 0x40 {
            if w0 != 0x108 {
                valid = true;
            } else {
                left2 = read_byte(cfg + 8);
                if left2 <= 3 {
                    valid = true;
                }
            }
        }
    }
    if !valid {
        let logged = unsafe { ext_08309e10(0x0833944C, 0x06099E5A, 3, w0) };
        unsafe { ext_08236f04(logged, 0x06099E5A, 3, w0) };
        return 0xFFFF_FFFF;
    }
    let slot = unsafe { ext_08226cd8(6, a2, left2, w0) };
    if (slot as i32) < 0 {
        let logged = unsafe { ext_08309e10(0x0833944C, 0x06099ED4, 1, slot) };
        unsafe { ext_08236f04(logged, 0x06099ED4, 1, slot) };
        return slot;
    }
    unsafe { ext_08309260(0x0833944C, 0x06099F2D, 0, w0) };
    let mut r1: u32 = 0x06099F2D;
    let mut r2: u32 = REGISTRY;
    let mut r3: u32 = 0;
    loop {
        if r3 == 7 {
            break;
        }
        let flag = read_byte(r2 + 32);
        r2 = r2.wrapping_add(ENTRY_STRIDE);
        if flag != 0 {
            r3 = r3.wrapping_add(1);
            continue;
        }
        let entry = REGISTRY.wrapping_add(ENTRY_STRIDE.wrapping_mul(r3));
        write_byte_wide(entry, slot);
        let type_word = read_word(cfg);
        write_word(entry + 4, type_word);
        let size_word = read_word(cfg + 4);
        write_word(entry + 8, size_word);
        if type_word == 0x108 {
            write_word(entry + 4, 0x100);
            let b8 = read_byte(cfg + 8);
            write_byte_wide(entry + 12, b8);
            let w16 = read_word(cfg + 12);
            write_word(entry + 16, w16);
            r1 = read_word(cfg + 16);
        } else {
            write_byte_wide(entry + 12, flag);
            write_word(entry + 16, 0xDEAD_DEAD);
            r1 = 0xDEAD_DEAD;
        }
        write_word(entry + 20, r1);
        write_word(entry + 24, a0);
        write_word(entry + 28, a1);
        write_byte_wide(entry + 32, 1);
        let bumped = read_byte(COUNT_BYTE).wrapping_add(1);
        write_byte_wide(COUNT_BYTE, bumped);
        r2 = 1;
        r3 = entry;
        break;
    }
    unsafe { ext_08236f04(REGISTRY, r1, r2, r3) };
    slot
}
