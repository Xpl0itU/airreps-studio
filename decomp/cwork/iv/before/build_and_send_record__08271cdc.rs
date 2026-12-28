//! S865 stock function at 0x08271cdc — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/0827/app_fn_08271cdc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).
//!
//! Name evidence: the body builds a record in its frame
//! (the four argument words, then the tag halfword
//! 0x200E and zeroed tail bytes) and passes the record's
//! address to the send callee, returning the send result
//! parked in the record.

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826bfb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn build_and_send_record__08271cdc(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame; the record at frame + 1000
    // is built in place and its address reaches callees.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary,
    // mirroring the C's access mix.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        core::ptr::write_volatile(bp.add(1000) as *mut u32, a0);
        core::ptr::write_volatile(bp.add(1004) as *mut u32, a1);
        core::ptr::write_volatile(bp.add(1008) as *mut u32, a2);
        core::ptr::write_volatile(bp.add(1012) as *mut u32, a3);
        ext_082832d0(a0, a1, a2, a3);
        ext_081fc2e4(0x0830F803, 0x0604A4C4, 0, a3);
        core::ptr::write_volatile(bp.add(1008) as *mut u16, 0x200E);
        core::ptr::write_volatile(bp.add(1010), 0);
        core::ptr::write_volatile(bp.add(1011), 0);
        core::ptr::write_volatile(bp.add(1012), 0);
        core::ptr::write_volatile(bp.add(1013), 0);
        core::ptr::write_volatile(bp.add(1014), 0);
        let v = ext_0826bfb0(
            frame_addr.wrapping_add(1000).wrapping_add(0x08),
            0,
            0x08272405,
            0x200E,
        );
        core::ptr::write_volatile(bp.add(1004) as *mut u32, v);
        ext_082832ec(v, 0, 0x08272405, 0x200E);
        core::ptr::read_volatile(bp.add(1004) as *const u32)
    }
}
