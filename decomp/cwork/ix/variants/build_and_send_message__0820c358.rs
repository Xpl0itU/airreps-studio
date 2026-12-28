//! S865 stock function at 0x0820c358 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/0820/app_fn_0820c358.c`, refactored in Task IV
//! batch 1 and restated to the Task IX idiom standard v2:
//! the 24-byte stack message is a safe `[u8; 24]` array
//! after initialisation — field writes and reads are
//! ordinary indexing and `to_le_bytes` stores, and the
//! buffer's address escapes to callees only as integer
//! arguments. The initialisation is an explicit element
//! loop: a zero-initialised array literal lowers to a
//! `__aeabi_memclr4` call on this chain (Task IX probe
//! evidence) and slice `fill` lowers to `__aeabi_memset`
//! (likewise refused), so the loop is the chain-honest
//! form. Behaviour transcribed statement by statement
//! from the shipped port; proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IX /
//! adjudication-ix.json).

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826f6b4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const NO_DEST: u32 = 0x03FFFFF1;

#[no_mangle]
pub extern "C" fn build_and_send_message__0820c358(field_word: u32, field_byte: u32, ctx: u32, dest: u32) -> u32 {
    // The C's message buffer lives in its scratch frame;
    // every byte is written before any read.
    let mut buf = core::mem::MaybeUninit::<[u8; 24]>::uninit();
    let bp = buf.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..24usize {
            core::ptr::write(bp.add(off), 0);
        }
    }
    let buf = unsafe { buf.assume_init_mut() };
    let buf_addr = buf.as_ptr() as u32;

    buf[15] = field_byte as u8;
    unsafe {
        ext_082665c0(buf_addr.wrapping_add(0x14), 0, 0x1C, ctx);
        ext_08309260(0x08338924, 0x06070B73, 1, field_byte & 0xFF);
    }
    if dest == 0 {
        return NO_DEST;
    }
    buf[18] = 0x1B;
    buf[19] = 0x33;
    buf[20] = 0;
    unsafe {
        ext_08309de0(
            buf_addr.wrapping_add(0x15),
            buf_addr.wrapping_add(0x0F),
            1,
            0x33,
        );
    }
    for (i, byte) in 4u16.to_le_bytes().iter().enumerate() {
        buf[16 + i] = *byte;
    }
    let stored_byte = buf[15] as u32;
    let _ = stored_byte;
    for (i, byte) in field_word.to_le_bytes().iter().enumerate() {
        buf[i] = *byte;
    }
    unsafe {
        ext_08309260(0x08338924, 0x06070BC6, 2, dest);
        ext_0826f6b4(dest, buf_addr.wrapping_add(0x10), 2, dest)
    }
}
