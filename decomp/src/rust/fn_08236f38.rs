//! S865 stock function at 0x08236f38 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0823/app_fn_08236f38.c` (gen_band render).
//! Idiom standard v2; proof via fw_opt_driver_rs.py
//! (see RESULTS-NC2A).
//!
//! Understanding: partial — it registers an entry
//! in the shared 7-entry x 0x24-byte audio stream
//! registry at 0x14235584, whose count byte lives
//! at 0x1423557A. After the lock callee, a count
//! above 6 logs and returns -1. Otherwise a slot
//! allocator callee runs; a negative slot logs and
//! is returned. A non-negative slot is written into
//! the first registry entry whose byte at +32 is
//! zero (word 0x100 at +4, word 0x10 at +8, the
//! first argument at +24, the second at +28, byte
//! 0 at +12, byte 1 at +32, the slot as a byte at
//! +0), the count byte is incremented, the unlock
//! callee runs with the leftover register state of
//! whichever path was taken, and the slot is
//! returned. Transcribed in the render's register
//! shape because the unlock callee's arguments are
//! exactly that leftover state.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte_wide, write_word};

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
pub extern "C" fn fn_08236f38(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    unsafe { ext_08236e94(a0, a1, a2, a3) };
    let count = read_byte(COUNT_BYTE);
    if count > 6 {
        let logged = unsafe { ext_08309e10(0x0833944C, 0x06099D1A, 1, 7) };
        unsafe { ext_08236f04(logged, 0x06099D1A, 1, 7) };
        return 0xFFFF_FFFF;
    }
    let slot = unsafe { ext_08226cd8(6, a2, a2, count) };
    if (slot as i32) < 0 {
        let logged = unsafe { ext_08309e10(0x0833944C, 0x06099D6F, 1, slot) };
        unsafe { ext_08236f04(logged, 0x06099D6F, 1, slot) };
        return slot;
    }
    let mut r0 = unsafe { ext_08309260(0x0833944C, 0x06099DC8, 0, count) };
    let mut r1: u32 = REGISTRY;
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
        // Claim this entry: r3 becomes its address,
        // r1 the value 0x100, r2 the flag 1, r0 the
        // (zero) flag byte — the state the unlock
        // callee receives.
        let offset = ENTRY_STRIDE.wrapping_mul(r3);
        let entry = REGISTRY.wrapping_add(offset);
        write_byte_wide(entry, slot);
        write_word(entry + 4, 0x100);
        write_word(entry + 8, 0x10);
        write_word(entry + 24, a0);
        write_word(entry + 28, a1);
        write_byte_wide(entry + 12, flag);
        write_byte_wide(entry + 32, 1);
        let bumped = read_byte(COUNT_BYTE).wrapping_add(1);
        write_byte_wide(COUNT_BYTE, bumped);
        r0 = flag;
        r1 = 0x100;
        r2 = 1;
        r3 = entry;
        break;
    }
    unsafe { ext_08236f04(r0, r1, r2, r3) };
    slot
}
