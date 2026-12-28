//! S865 stock function at 0x082afc58 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ3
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

extern "C" {
    fn ext_082aed98(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082aeda8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082afc14(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b5ba8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b7878(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082afc58(word0: u32, word1: u32, word2: u32, _unused3: u32) -> u32 {
    const BLOCK: u32 = 0x14242404;
    const REGS: u32 = 0xB0010000;
    // Volatile seed stores into the block: the unsafe
    // boundary, as in the C.
    unsafe {
        core::ptr::write_volatile(BLOCK.wrapping_add(122) as *mut u16, 0xE2BA);
        core::ptr::write_volatile(BLOCK.wrapping_add(124) as *mut u32, 0x00280030);
        core::ptr::write_volatile(BLOCK.wrapping_add(128) as *mut u16, 0x20);
    }
    // FFI chain, threading the running result, with the
    // block byte store in the C's position: the unsafe
    // boundary. The chain binds each ext_ name to the stock
    // callee.
    let result = unsafe {
        let mut t = ext_082afc14(word0, word1, word2, 0x20);
        t = ext_08309de0(0x14242C0C, 0x0832F9EA, 0x18, 0x20);
        core::ptr::write_volatile(BLOCK.wrapping_add(2049) as *mut u8, 3);
        t = ext_082aed98(t, 0x0832F9EA, 0x18, 3);
        t = ext_082aeda8(t, 0x0832F9EA, 0x18, 3);
        t = ext_082b5ba8(t, 0x0832F9EA, 0x18, 3);
        ext_082b7878(t, 0x0832F9EA, 0x18, 3)
    };
    // Volatile publish stores and the two read-modify-write
    // passes on the register halfword: the unsafe boundary.
    unsafe {
        core::ptr::write_volatile(0x14242C50 as *mut u32, 0x0429708C);
        core::ptr::write_volatile(REGS.wrapping_add(748) as *mut u32, 0x0429708C);
        let raised = 0x0429708Cu32.wrapping_add(0x40);
        core::ptr::write_volatile(0x14242C4C as *mut u32, raised);
        core::ptr::write_volatile(REGS.wrapping_add(760) as *mut u32, raised);
        core::ptr::write_volatile(0x14242400 as *mut u32, 0x04249340);
        let half = core::ptr::read_volatile(REGS.wrapping_add(758) as *const u16) as u32;
        core::ptr::write_volatile(REGS.wrapping_add(758) as *mut u16, (half | 0x1000) as u16);
        let half2 = core::ptr::read_volatile(REGS.wrapping_add(758) as *const u16) as u32;
        core::ptr::write_volatile(REGS.wrapping_add(758) as *mut u16, (half2 & !0x4000) as u16);
    }
    result
}
