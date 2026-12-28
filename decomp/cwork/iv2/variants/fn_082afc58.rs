//! S865 stock function at 0x082afc58 — Rust port (Task IR2),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ3
//! readability rewrite in `src/app/082a/app_fn_082afc58.c`.
//!
//! What it does (traced from the body): a straight-line
//! bring-up sequence. It seeds three fields of the block
//! at 0x14242404 (halfword 0xE2BA at +122, word 0x00280030
//! at +124, halfword 0x20 at +128), then runs a chain of
//! six callees over the constant block 0x0832F9EA (the
//! first with the caller's three arguments and tail 0x20,
//! the rest threading the running result with tails 0x20,
//! then 3), storing byte 3 at block + 2049 midway. It then
//! publishes 0x0429708C to 0x14242C50 and register +748,
//! 0x0429708C + 0x40 to 0x14242C4C and register +760, and
//! 0x04249340 to 0x14242400, and finishes with two
//! read-modify-write passes on the halfword at register
//! +758 (set bit 0x1000, then clear bit 0x4000). The last
//! chain result is returned. The fourth argument is unused.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082aed98(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082aeda8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082afc14(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b5ba8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b7878(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const BLOCK: u32 = 0x14242404;
const REGS: u32 = 0xB0010000;

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn write_byte(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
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
fn read_halfword(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

#[no_mangle]
pub extern "C" fn fn_082afc58(word0: u32, word1: u32, word2: u32, _unused3: u32) -> u32 {
    write_halfword(BLOCK.wrapping_add(122), 0xE2BA);
    write_word(BLOCK.wrapping_add(124), 0x00280030);
    write_halfword(BLOCK.wrapping_add(128), 0x20);
    // The callee chain, threading the running result, with
    // the block byte store in the C's position: one scoped
    // block for the call group.
    let result = unsafe {
        let mut t = ext_082afc14(word0, word1, word2, 0x20);
        t = ext_08309de0(0x14242C0C, 0x0832F9EA, 0x18, 0x20);
        write_byte(BLOCK.wrapping_add(2049), 3);
        t = ext_082aed98(t, 0x0832F9EA, 0x18, 3);
        t = ext_082aeda8(t, 0x0832F9EA, 0x18, 3);
        t = ext_082b5ba8(t, 0x0832F9EA, 0x18, 3);
        ext_082b7878(t, 0x0832F9EA, 0x18, 3)
    };
    write_word(0x14242C50, 0x0429708C);
    write_word(REGS.wrapping_add(748), 0x0429708C);
    let raised = 0x0429708Cu32.wrapping_add(0x40);
    write_word(0x14242C4C, raised);
    write_word(REGS.wrapping_add(760), raised);
    write_word(0x14242400, 0x04249340);
    let half = read_halfword(REGS.wrapping_add(758));
    write_halfword(REGS.wrapping_add(758), (half | 0x1000) as u16);
    let half2 = read_halfword(REGS.wrapping_add(758));
    write_halfword(REGS.wrapping_add(758), (half2 & !0x4000) as u16);
    result
}
