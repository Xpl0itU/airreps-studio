//! S865 stock function at 0x0820c358 — Rust port (Task IR),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ readability rewrite in
//! `src/app/0820/app_fn_0820c358.c`.
//!
//! What it does (traced from the body): builds a message
//! in a 24-byte local buffer — the caller's field byte at
//! +15, a clear of the tail at +0x14, a trace call, the
//! marker bytes 0x1B/0x33/0 at +18..+20, a copy helper
//! into +0x15, the halfword 4 at +16, and the field byte
//! widened into the word at +0 — then sends it to `dest`
//! through the send helper (buffer + 0x10) after a second
//! trace call. A null `dest` returns 0x03FFFFF1 after the
//! buffer is built. Returns the send helper's result.

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826f6b4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn build_and_send_message__0820c358(dest: u32, field_byte: u32, _unused2: u32, ctx: u32) -> u32 {
    // The C's 24-byte stack buffer, 4-aligned here by
    // construction ([u32; 6]); only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut buf = core::mem::MaybeUninit::<[u32; 6]>::uninit();
    let bp = buf.as_mut_ptr() as *mut u8;
    // FFI calls and buffer accesses: the unsafe boundary,
    // mirroring the C's volatile/plain mix.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(24) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let buf_addr = bp as u32;
        let buf_slice = core::slice::from_raw_parts_mut(bp, 24);
        buf_slice[15..16].copy_from_slice(&[field_byte as u8]);
        ext_082665c0(buf_addr.wrapping_add(0x14), 0, 0x1C, ctx);
        ext_08309260(0x08338924, 0x06070B73, 1, field_byte & 0xFF);
        if dest == 0 {
            return 0x03FFFFF1;
        }
        core::ptr::write(bp.add(18), 0x1B);
        core::ptr::write(bp.add(19), 0x33);
        core::ptr::write(bp.add(20), 0);
        ext_08309de0(buf_addr.wrapping_add(0x15), buf_addr.wrapping_add(0x0F), 1, 0x33);
        core::ptr::write(bp.add(16) as *mut u16, 4u16);
        let field_word = core::ptr::read(bp.add(15)) as u32;
        core::ptr::write(bp as *mut u32, field_word);
        ext_08309260(0x08338924, 0x06070BC6, 2, dest);
        ext_0826f6b4(dest, buf_addr.wrapping_add(0x10), 2, dest)
    }
}
