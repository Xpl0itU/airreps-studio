//! S865 stock function at 0x0825e8fc — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/0825/app_fn_0825e8fc.c`.
//!
//! What it does (traced from the body): a null source
//! pointer takes a reporting tail call and returns its
//! result. Otherwise it reads the byte at the source,
//! reports it through the same reporting callee, re-reads
//! the byte (the C reads it twice), stores it at
//! table_base + 50 where table_base is the word at
//! 0x1423B38C, runs a worker callee with the report result,
//! the byte, and the base, then re-reads the base and
//! returns the byte at base + 15. Arguments 1 and 2 are
//! unused; the fourth is the context forwarded to the
//! reporting callee.

#![no_std]

extern "C" {
    fn ext_0825b088(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825e1dc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0825e8fc(src: u32, _unused1: u32, _unused2: u32, ctx: u32) -> u32 {
    if src == 0 {
        // FFI reporting tail call: the unsafe boundary, as
        // in the C.
        return unsafe { ext_08309260(0x08339008, 0x060BA07F, 0, ctx) };
    }
    // Volatile read of the source byte: the unsafe
    // boundary.
    let first_byte = unsafe { core::ptr::read_volatile(src as *const u8) } as u32;
    // FFI reporting call: the unsafe boundary. The chain
    // binds each ext_ name to the stock callee.
    let report = unsafe { ext_08309260(0x08339008, 0x060BA0CF, 1, first_byte) };
    // Volatile re-read of the source byte and of the table
    // base word, and the store into the table: the unsafe
    // boundary.
    let (byte, base) = unsafe {
        let byte = core::ptr::read_volatile(src as *const u8) as u32;
        let base = core::ptr::read_volatile(0x1423B38C as *const u32);
        core::ptr::write_volatile(base.wrapping_add(50) as *mut u8, byte as u8);
        (byte, base)
    };
    // FFI worker call: the unsafe boundary.
    unsafe {
        ext_0825b088(report, 0x060BA0CF, byte, base);
    }
    // Volatile re-read of the base and of the selector
    // byte: the unsafe boundary.
    let (base, sel) = unsafe {
        let base = core::ptr::read_volatile(0x1423B38C as *const u32);
        let sel = core::ptr::read_volatile(base.wrapping_add(15) as *const u8) as u32;
        (base, sel)
    };
    if sel == 2 {
        return unsafe { ext_0825e1dc(sel, 0x060BA0CF, byte, base) };
    }
    sel
}
