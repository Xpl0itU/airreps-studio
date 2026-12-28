//! S865 stock function at 0x0835b994 — Rust port (Task IR3),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ4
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

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08342ba0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834baf4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e14c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e598(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08365b34(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08365cf4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const TABLE: u32 = 0x04025B98;
const REGS: u32 = 0xB0010000;
const COUNT_BASE: u32 = 0x14245CF6;
const STATE: u32 = 0x0402445C;

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_word(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[inline(always)]
fn read_halfword(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

#[inline(always)]
fn write_word(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[inline(always)]
fn write_halfword(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

#[inline(always)]
fn write_byte(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn fn_0835b994(_unused0: u32, word1: u32, word2: u32, _unused3: u32) -> u32 {
    let record = read_word(TABLE.wrapping_add(556));
    let word12 = read_word(record.wrapping_add(12));
    let word4 = read_word(record.wrapping_add(4));
    let first = unsafe { ext_0834baf4(0x14, word1, word2, record) };
    let counter: u32 = 0x14245C34;
    write_word(counter, read_word(counter).wrapping_add(1));
    let count = read_halfword(COUNT_BASE.wrapping_add(8)).wrapping_add(1);
    write_halfword(COUNT_BASE.wrapping_add(8), count as u16);
    unsafe { ext_0835e14c(first, word1, COUNT_BASE, count) };
    write_word(REGS.wrapping_add(388), word4);
    unsafe { ext_0835e598(word12.wrapping_add(0x48), word1, COUNT_BASE, count) };
    let half688 = read_halfword(TABLE.wrapping_add(688));
    unsafe { ext_08365b34(half688, word1, COUNT_BASE, count) };
    let half690 = read_halfword(TABLE.wrapping_add(690));
    unsafe { ext_08365cf4(half690, word1, COUNT_BASE, count) };
    let result = unsafe { ext_08342ba0(0x14245C54, word12, 5, count) };
    write_word(word12, !read_word(word12));
    write_word(REGS.wrapping_add(416), 0xE3);
    write_byte(REGS.wrapping_add(420), 1);
    write_halfword(TABLE.wrapping_add(538), 0);
    write_byte(STATE.wrapping_add(32), 0);
    write_word(STATE.wrapping_add(28), 6);
    write_word(STATE.wrapping_add(20), 0x04019569);
    result
}
