//! S865 stock function at 0x08297efc — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ4
//! readability rewrite in `src/app/0829/app_fn_08297efc.c`.
//!
//! What it does (traced from the body): builds a record in
//! its 2048-byte frame at frame + 992 (first 1024 bytes
//! zeroed): the halfword from the source record at +22
//! lands at +1004, the constant 0xFDC2 at +1008, byte 4 at
//! +1010, the record's own self pointer (frame + 1004) at
//! the unaligned word +1011, and the second argument's low
//! halfword at +1006. It then runs a setup callee, a
//! middle callee whose result is parked at frame + 996,
//! and a forwarding callee, and returns the parked result.
//! The fourth argument is unused; the third is forwarded
//! to the setup callee only.

#![no_std]

extern "C" {
    fn ext_0826bfb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08297efc(record: u32, field: u32, arg2: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); only raw-pointer accesses
    // below touch it, exactly as the C does. The record
    // stores are the C's own partly unaligned, overlapping
    // ones, transcribed in its order.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    // Volatile zeroing of the frame's first 1024 bytes,
    // the chain's frame model: the unsafe boundary.
    unsafe {
        let mut zp = frame_ptr;
        while zp < frame_ptr.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = frame_ptr as u32;
    let self_ptr = frame_addr.wrapping_add(992).wrapping_add(0x0C);
    // Volatile record construction in the frame, in the
    // C's store order (the +1011 word store is unaligned,
    // as in the C): the unsafe boundary.
    unsafe {
        let head = core::ptr::read_unaligned(record.wrapping_add(22) as *const u16);
        core::ptr::write_volatile(frame_ptr.add(1004) as *mut u16, head);
        core::ptr::write_volatile(frame_ptr.add(1008) as *mut u16, 0xFDC2u16);
        core::ptr::write_volatile(frame_ptr.add(1010) as *mut u8, 4u8);
        core::ptr::write_unaligned(frame_ptr.add(1011) as *mut u32, self_ptr);
        core::ptr::write_volatile(frame_ptr.add(1006) as *mut u16, field as u16);
    }
    // FFI calls on the frame record: the unsafe boundary.
    // The chain binds each ext_ name to the stock callee.
    let mid_result = unsafe {
        ext_082832d0(record, field, arg2, self_ptr);
        ext_0826bfb0(
            frame_addr.wrapping_add(992).wrapping_add(0x10),
            0,
            0x08297D99,
            self_ptr,
        )
    };
    // Volatile park of the middle result and the
    // forwarding call: the unsafe boundary.
    unsafe {
        core::ptr::write_volatile(frame_ptr.add(996) as *mut u32, mid_result);
        ext_082832ec(mid_result, 0, 0x08297D99, self_ptr);
        core::ptr::read_volatile(frame_ptr.add(996) as *const u32)
    }
}
