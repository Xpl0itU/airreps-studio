//! S865 stock function at 0x0825fa00 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ3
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

extern "C" {
    fn ext_0824b548(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825cdb4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825f71a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825f954(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0825fa00(word0: u32, guard: u32, mode: u32, ctx: u32) -> u32 {
    const BLOCK: u32 = 0x1423B3DC;
    if mode != 1 {
        return word0;
    }
    if guard != 0x40 {
        return word0;
    }
    // FFI worker call: the unsafe boundary, as in the C.
    // The chain binds each ext_ name to the stock callee.
    let worked = unsafe { ext_0825cdb4(word0, guard, mode, ctx) };
    if worked == 0 {
        return 0;
    }
    // FFI reporting call: the unsafe boundary.
    unsafe {
        ext_08309260(0x08339008, 0x060BB93C, 0, ctx);
    }
    // Volatile flag-byte clear-and-notify for block + 2:
    // the unsafe boundary.
    unsafe {
        let flag2 = core::ptr::read_volatile(BLOCK.wrapping_add(2) as *const u8) as u32;
        if flag2 != 0 {
            core::ptr::write_volatile(BLOCK.wrapping_add(2) as *mut u8, 0);
            ext_0825f71a(mode, 0x060BB93C, 0, 0);
        }
    }
    // Volatile flag-byte clear-and-notify for block + 3:
    // the unsafe boundary.
    unsafe {
        let flag3 = core::ptr::read_volatile(BLOCK.wrapping_add(3) as *const u8) as u32;
        if flag3 != 0 {
            core::ptr::write_volatile(BLOCK.wrapping_add(3) as *mut u8, 0);
            ext_0825f71a(7, 0x060BB93C, 0, 0);
        }
    }
    // Volatile read of block + 4, its callee, and the
    // clears of bytes +4/+0/+1: the unsafe boundary.
    unsafe {
        let byte4 = core::ptr::read_volatile(BLOCK.wrapping_add(4) as *const u8) as u32;
        ext_0825f954(byte4, 0x060BB93C, 0, 0);
        core::ptr::write_volatile(BLOCK.wrapping_add(4) as *mut u8, 0);
        core::ptr::write_volatile(BLOCK as *mut u8, 0);
        core::ptr::write_volatile(BLOCK.wrapping_add(1) as *mut u8, 0);
    }
    // FFI final call: the unsafe boundary.
    let fin = unsafe { ext_0824b548(1, 0x060BB93C, 0, 0) };
    if fin == 0 {
        return 0;
    }
    1
}
