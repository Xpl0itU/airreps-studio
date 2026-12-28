//! S865 stock function at 0x08364e20 — Rust port (Task IR4
//! batch 1), refactored under Task IV to the human-written
//! bar; entry name per the Task IS decision for this
//! record.
//! Original: the readability rewrite in
//! `src/app/0836/app_fn_08364e20.c`.
//!
//! What it does (traced from the body): allocates a block
//! of `payload_size` + 0x1C bytes through the allocator
//! helper, returns 0 if none, clears the first 0x14 bytes
//! and the 4 bytes at +0x18 through the clear helper, then
//! writes the header: size halfword 0x1C at +0 and +18,
//! halfword 0 at +8, `payload_size` at +16, byte 2 at +12.
//! Returns the block.

#![no_std]

extern "C" {
    fn ext_08346e74(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366578(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn get_record_init_fields__08364e20(
    payload_size: u32,
    _unused1: u32,
    alloc_ctx: u32,
    ctx: u32,
) -> u32 {
    // FFI calls: the unsafe boundary.
    let block = unsafe { ext_08346e74(payload_size.wrapping_add(0x1C), 1, alloc_ctx, ctx) };
    if block == 0 {
        return 0;
    }
    // Clear calls and volatile header stores through the
    // callee-supplied block address: the unsafe boundary.
    unsafe {
        ext_08366578(block, 0, 0x14, ctx);
        core::ptr::write_volatile(block as *mut u16, 0x1C);
        core::ptr::write_volatile((block as *mut u8).add(18) as *mut u16, 0x1C);
        ext_08366578(block.wrapping_add(0x18), 0, 4, 0x1C);
        core::ptr::write_volatile((block as *mut u8).add(8) as *mut u16, 0);
        core::ptr::write_volatile((block as *mut u8).add(16) as *mut u16, payload_size as u16);
        core::ptr::write_volatile((block as *mut u8).add(12), 2);
    }
    block
}
