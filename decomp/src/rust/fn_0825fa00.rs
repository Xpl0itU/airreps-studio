//! S865 stock function at 0x0825fa00 — Rust port (Task IR2),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ3
//! readability rewrite in `src/app/0825/app_fn_0825fa00.c`.
//!
//! What it does (traced from the body): a guarded teardown
//! sequence over the flag block at 0x1423B3DC. Unless the
//! third argument is 1 and the second is 0x40, the first
//! argument is returned untouched. A worker callee runs
//! and a zero result returns 0. After a reporting call, the
//! flag bytes at block + 2 and block + 3 are each, if
//! nonzero, cleared and reported through a notify callee
//! (with the third argument, resp. 7, as its first slot);
//! the byte at block + 4 is passed to another callee and
//! cleared, as are bytes +0 and +1. A final callee's zero
//! returns 0; otherwise the function returns 1.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0824b548(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825cdb4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825f71a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825f954(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0824aa70(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const BLOCK: u32 = 0x1423B3DC;

// Scoped volatile byte helpers over the flag block: one
// raw operation each, mirroring the C's accesses.
#[inline(always)]
fn read_flag(offset: u32) -> u32 {
    unsafe { core::ptr::read_volatile(BLOCK.wrapping_add(offset) as *const u8) as u32 }
}

#[inline(always)]
fn clear_flag(offset: u32) {
    unsafe { core::ptr::write_volatile(BLOCK.wrapping_add(offset) as *mut u8, 0) }
}

#[no_mangle]
pub extern "C" fn fn_0825fa00(word0: u32, guard: u32, mode: u32, ctx: u32) -> u32 {
    if mode != 1 {
        return word0;
    }
    if guard != 0x40 {
        return word0;
    }
    let worked = unsafe { ext_0825cdb4(word0, guard, mode, ctx) };
    if worked == 0 {
        return 0;
    }
    unsafe { ext_08309260(0x08339008, 0x060BB93C, 0, ctx) };
    if read_flag(2) != 0 {
        clear_flag(2);
        unsafe { ext_0825f71a(mode, 0x060BB93C, 0, 0) };
    }
    if read_flag(3) != 0 {
        clear_flag(3);
        unsafe { ext_0825f71a(7, 0x060BB93C, 0, 0) };
    }
    let byte4 = read_flag(4);
    unsafe { ext_0825f954(byte4, 0x060BB93C, 0, 0) };
    clear_flag(4);
    clear_flag(0);
    clear_flag(1);
    let fin = unsafe { ext_0824b548(1, 0x060BB93C, 0, 0) };
    if fin == 0 {
        return 0;
    }
    // OZ P1-L7 fix (ASM-AUDIT-P1K6 §2.5): stock's success
    // exit tail-calls the indexed dispatch 0x824aa70 with
    // r0 = 1; returning 1 never dispatched. See the C twin.
    unsafe { ext_0824aa70(1, 0x060BB93C, 0, ctx) }
}
