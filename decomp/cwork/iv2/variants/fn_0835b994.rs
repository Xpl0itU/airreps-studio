//! S865 stock function at 0x0835b994 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ4
//! readability rewrite in `src/app/0835/app_fn_0835b994.c`.
//!
//! What it does (traced from the body): a sibling of the
//! fn_08355554 bring-up shape over the table at
//! 0x04025B98, driven by the record pointer at table + 556.
//! It reads two words through that pointer (+12 and +4),
//! runs a first callee with the pointer as its tail,
//! increments the counter word at 0x14245C34 and the
//! halfword counter at 0x14245CF6 + 8 (the incremented
//! value threads through the middle callees), stores the
//! +4 word to the register block at 0xB0010000 + 388, runs
//! three more callees (the +12 word + 0x48, and the table
//! halfwords at +688 and +690), then a callee on
//! (0x14245C54, the +12 word, 5, count) whose result is
//! returned. Finally it inverts the word at the +12 word's
//! address, writes 0xE3 to register +416 and 1 to +420,
//! clears the table halfword at +538 and the byte at
//! 0x0402445C + 32, and stores 6 and 0x04019569 at
//! 0x0402445C + 28 and +20. Arguments 0 and 3 are unused.

#![no_std]

extern "C" {
    fn ext_08342ba0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834baf4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e14c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e598(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08365b34(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08365cf4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0835b994(_unused0: u32, word1: u32, word2: u32, _unused3: u32) -> u32 {
    const TABLE: u32 = 0x04025B98;
    const REGS: u32 = 0xB0010000;
    const COUNT_BASE: u32 = 0x14245CF6;
    // Volatile reads of the record pointer and its two
    // words: the unsafe boundary, as in the C.
    let (record, word12, word4) = unsafe {
        let record = core::ptr::read_volatile(TABLE.wrapping_add(556) as *const u32);
        let word12 = core::ptr::read_volatile(record.wrapping_add(12) as *const u32);
        let word4 = core::ptr::read_volatile(record.wrapping_add(4) as *const u32);
        (record, word12, word4)
    };
    // FFI first call: the unsafe boundary. The chain binds
    // each ext_ name to the stock callee.
    let first = unsafe { ext_0834baf4(0x14, word1, word2, record) };
    // Volatile counter increments (word, then halfword):
    // the unsafe boundary.
    let count = unsafe {
        let counter: u32 = 0x14245C34;
        core::ptr::write_volatile(
            counter as *mut u32,
            core::ptr::read_volatile(counter as *const u32).wrapping_add(1),
        );
        let count = (core::ptr::read_volatile(COUNT_BASE.wrapping_add(8) as *const u16) as u32)
            .wrapping_add(1);
        core::ptr::write_volatile(COUNT_BASE.wrapping_add(8) as *mut u16, count as u16);
        count
    };
    // FFI middle calls with the register store between
    // them, in the C's order: the unsafe boundary.
    unsafe {
        ext_0835e14c(first, word1, COUNT_BASE, count);
        core::ptr::write_volatile(REGS.wrapping_add(388) as *mut u32, word4);
        ext_0835e598(word12.wrapping_add(0x48), word1, COUNT_BASE, count);
        ext_08365b34(
            core::ptr::read_volatile(TABLE.wrapping_add(688) as *const u16) as u32,
            word1,
            COUNT_BASE,
            count,
        );
        ext_08365cf4(
            core::ptr::read_volatile(TABLE.wrapping_add(690) as *const u16) as u32,
            word1,
            COUNT_BASE,
            count,
        );
    }
    // FFI result call: the unsafe boundary.
    let result = unsafe { ext_08342ba0(0x14245C54, word12, 5, count) };
    // Volatile tail stores, in the C's order: the unsafe
    // boundary.
    unsafe {
        core::ptr::write_volatile(
            word12 as *mut u32,
            !core::ptr::read_volatile(word12 as *const u32),
        );
        core::ptr::write_volatile(REGS.wrapping_add(416) as *mut u32, 0xE3);
        core::ptr::write_volatile(REGS.wrapping_add(420) as *mut u8, 1u8);
        let state: u32 = 0x0402445C;
        core::ptr::write_volatile(TABLE.wrapping_add(538) as *mut u16, 0u16);
        core::ptr::write_volatile(state.wrapping_add(32) as *mut u8, 0u8);
        core::ptr::write_volatile(state.wrapping_add(28) as *mut u32, 6);
        core::ptr::write_volatile(state.wrapping_add(20) as *mut u32, 0x04019569);
    }
    result
}
