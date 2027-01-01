//! S865 stock function at 0x081dbf6c — Rust port (Task IR),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/081d/app_fn_081dbf6c.c`.
//!
//! What it does (traced from the body): a fixed setup
//! sequence around the fixed block G (0x1420A6B4): a mode
//! callee runs in mode 0, the byte at G + 16 feeds a second
//! callee, the mode callee runs again in mode 1 together
//! with a third callee, and a reporting callee's result is
//! kept. If the flag byte at 0x1420A7DB has bit 0 clear,
//! that result is returned. Else, if the byte at
//! 0x1420A39D is zero, a discarded volatile read at
//! 0x1420A7DB + 1 is performed (for its effect, as in the
//! C) and 0 is returned. Otherwise the byte is shifted
//! into bits 20.. of the word at base + 76, where base is
//! the word at 0x14206D88, stored back, and returned. The
//! first two arguments are unused; the last two are
//! forwarded to the setup callees.

#![no_std]

extern "C" {
    fn ext_081dbaa0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081db8ac(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081db9f0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081dba0c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081dbf6c(_unused0: u32, _unused1: u32, word2: u32, word3: u32) -> u32 {
    const BLOCK: u32 = 0x1420A6B4;
    // FFI mode-0 call: the unsafe boundary. The chain binds
    // each ext_ name to the stock callee.
    unsafe { ext_081dba0c(1, 0, word2, word3) };
    // Volatile byte load at BLOCK + 16, as the C performs
    // it: the unsafe boundary.
    let byte16 = unsafe { core::ptr::read_volatile((BLOCK + 16) as *const u8) } as u32;
    // FFI setup calls carrying the byte and the block: the
    // unsafe boundary.
    unsafe {
        ext_081db8ac(0, byte16, word2, BLOCK);
        ext_081dba0c(1, 1, word2, BLOCK);
        ext_081db9f0(1, 1, word2, BLOCK);
    }
    // FFI reporting call: the unsafe boundary.
    let report = unsafe { ext_08309260(0x08338DBC, 0x0600F156, 0, BLOCK) };
    // Volatile load of the fixed flag byte: the unsafe
    // boundary.
    let flag = unsafe { core::ptr::read_volatile(0x1420A7DB as *const u8) } as u32;
    if flag & 1 == 0 {
        return report;
    }
    // Volatile load of the fixed value byte: the unsafe
    // boundary.
    let value = unsafe { core::ptr::read_volatile(0x1420A39D as *const u8) } as u32;
    if value == 0 {
        // OC Phase 1 (NX R1 F5): stock shifts this byte
        // left 15 and tail-calls 0x081dbaa0 with
        // (0, byte << 15, 0x1420A39D, entry word3).
        let next = unsafe { core::ptr::read_volatile((0x1420A7DB + 1) as *const u8) } as u32;
        return unsafe { ext_081dbaa0(0, next << 15, 0x1420A39D, word3) };
    }
    // Volatile read-modify-write of the word at
    // base + 76 through the fixed base pointer: the unsafe
    // boundary.
    unsafe {
        let base = core::ptr::read_volatile(0x14206D88 as *const u32);
        let word = core::ptr::read_volatile((base + 76) as *const u32);
        let merged = word | (value << 20);
        core::ptr::write_volatile((base + 76) as *mut u32, merged);
        merged
    }
}
