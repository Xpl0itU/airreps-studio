//! S865 stock function at 0x082609b8 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ2 readability rewrite in
//! `src/app/0826/app_fn_082609b8.c`. Rewritten to idiom
//! standard v2 under Task IV3 (scoped volatile helpers,
//! control flow in safe code).
//!
//! What it does (traced from the body): drives the flag
//! byte at 0x1423B45B toward the requested state —
//! `set_request` non-zero sets it, zero clears it —
//! notifying the change helper only when the flag
//! actually flips, with trace-helper calls before and
//! after carrying the flag value of the moment. The flag
//! is reloaded before each use, exactly as the C performs
//! it; returns the final trace call's result.

#![no_std]

extern "C" {
    fn ext_081d6b70(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The flag byte's fixed address.
const FLAG: u32 = 0x1423B45B;

/// Volatile read of the flag byte (reloaded before
/// each use, as the C performs it).
#[inline(always)]
fn read_flag() -> u32 {
    unsafe { core::ptr::read_volatile(FLAG as *const u8) as u32 }
}

/// Volatile store of the flag byte.
#[inline(always)]
fn write_flag(value: u8) {
    unsafe { core::ptr::write_volatile(FLAG as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn set_or_clear_flag__082609b8(set_request: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let flag_entry = read_flag();
    unsafe { ext_08309260(0x08339008, 0x060BD4A9, 2, flag_entry) };
    let flag_now = read_flag();
    // MS-G restatement: the two branches are one rule --
    // the target flag is 1 iff set_request != 0, and the
    // write + call happen iff the current flag differs
    // (case table identical on all four combinations).
    let target = if set_request != 0 { 1 } else { 0 };
    if flag_now != target {
        write_flag(target as u8);
        unsafe { ext_081d6b70(2, target, 2, flag_now) };
    }
    let flag_final = read_flag();
    unsafe { ext_08309260(0x08339008, 0x060BD507, 3, flag_final) }
}
