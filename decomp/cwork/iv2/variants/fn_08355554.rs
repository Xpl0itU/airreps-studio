//! S865 stock function at 0x08355554 — Rust port (Task IR),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ2
//! readability rewrite in `src/app/0835/app_fn_08355554.c`.
//!
//! What it does (traced from the body): a fixed bring-up
//! sequence for the record selected by the index byte at
//! 0x0402445C: the record base is index * 0x1B4 +
//! 0x04025B98. A first callee's result threads through the
//! sequence. The record word at +1404 is written to the
//! register block at 0xB0010000 + 388 and fed to a second
//! callee; the word at +1412 (plus 0x48) goes to a third
//! (with the first word still in the fourth slot); the
//! byte at 0x04025B98 + 925 is copied to register +1297,
//! +1296 is cleared, the constant 0xEB31 is written to
//! register +416 and 1 to +420; the record halfword at
//! +1676 feeds two more callees; the running result is
//! stored at 0x14245CB0, 6 is stored at 0x0402445C + 28 and
//! 0x04012BBD at +20, and the result is returned. The first
//! argument is unused; arguments 1..3 thread through the
//! callees.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0834baf4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e14c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e52c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e598(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08365b34(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const STATE: u32 = 0x0402445C;
const REGS: u32 = 0xB0010000;
const TABLE: u32 = 0x04025B98;

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_byte(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[inline(always)]
fn read_word(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[inline(always)]
fn read_halfword(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

#[inline(always)]
fn write_byte(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[inline(always)]
fn write_word(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_08355554(_unused0: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    let index = read_byte(STATE);
    let mut result = unsafe { ext_0834baf4(9, word1, word2, word3) };
    let rec = 0x1B4u32.wrapping_mul(index).wrapping_add(TABLE);
    let word1404 = read_word(rec.wrapping_add(1404));
    write_word(REGS.wrapping_add(388), word1404);
    result = unsafe { ext_0835e14c(result, word1, word2, word1404) };
    let word1412 = read_word(rec.wrapping_add(1412));
    result = unsafe { ext_0835e598(word1412.wrapping_add(0x48), word1, word2, word1404) };
    write_byte(REGS.wrapping_add(1297), read_byte(TABLE.wrapping_add(925)) as u8);
    write_byte(REGS.wrapping_add(1296), 0);
    write_word(REGS.wrapping_add(416), 0xEB31);
    write_byte(REGS.wrapping_add(420), 1);
    let half = read_halfword(rec.wrapping_add(1676));
    let stepped = unsafe { ext_08365b34(half, word1, word2, 1) };
    result = unsafe { ext_0835e52c(stepped, word1, word2, 1) };
    write_word(0x14245CB0, result);
    write_word(STATE.wrapping_add(28), 6);
    write_word(STATE.wrapping_add(20), 0x04012BBD);
    result
}
