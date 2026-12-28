//! S865 stock function at 0x08271cdc — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ4 readability rewrite in
//! `src/app/0827/app_fn_08271cdc.c`.
//!
//! What it does (traced from the body; the port's original
//! name evidence): builds a record in the chain's frame
//! model at frame + 1000 — the four argument words, then
//! the tag halfword 0x200E at +1008 with the tail bytes
//! +1010..+1014 zeroed — notifies two helpers, sends the
//! record through the send helper, parks its result in
//! the record's second word, notifies the last helper,
//! and returns the parked result.

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826bfb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn build_and_send_record__08271cdc(word0: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    // The C's 2048-byte frame; the record at frame + 1000
    // is built in place and its address reaches callees.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary
    // (the chain's frame model), mirroring the C's mix.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        core::ptr::write_volatile(bp.add(1000) as *mut u32, word0);
        core::ptr::write_volatile(bp.add(1004) as *mut u32, word1);
        core::ptr::write_volatile(bp.add(1008) as *mut u32, word2);
        core::ptr::write_volatile(bp.add(1012) as *mut u32, word3);
        ext_082832d0(word0, word1, word2, word3);
        ext_081fc2e4(0x0830F803, 0x0604A4C4, 0, word3);
        core::ptr::write_volatile(bp.add(1008) as *mut u16, 0x200E);
        core::ptr::write_volatile(bp.add(1010), 0);
        core::ptr::write_volatile(bp.add(1011), 0);
        core::ptr::write_volatile(bp.add(1012), 0);
        core::ptr::write_volatile(bp.add(1013), 0);
        core::ptr::write_volatile(bp.add(1014), 0);
        let sent = ext_0826bfb0(
            frame_addr.wrapping_add(1000).wrapping_add(0x08),
            0,
            0x08272405,
            0x200E,
        );
        core::ptr::write_volatile(bp.add(1004) as *mut u32, sent);
        ext_082832ec(sent, 0, 0x08272405, 0x200E);
        core::ptr::read_volatile(bp.add(1004) as *const u32)
    }
}
