//! S865 stock function at 0x082840a4 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ4
//! readability rewrite in `src/app/0828/app_fn_082840a4.c`.
//!
//! What it does (traced from the body): builds a record in
//! its 2048-byte frame at frame + 976 (first 1024 bytes
//! zeroed) from the source record the first argument
//! points at: after a setup callee forwarded all four
//! arguments, it stores the constant 0x08283941 at
//! frame + 996 and copies the source's words at +8 and
//! +12 and the halfword at +4 into frame + 1004/+1012/
//! +1000. Two middle callees run on the record address
//! (frame + 988) with the source's first and last words;
//! the second's result is normalised (0x03FFFFF9 becomes
//! 0), stored at frame + 980, reported to a final callee,
//! and returned.

#![no_std]

extern "C" {
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283fe4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082840a4(record: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); the record at frame + 976
    // is built in place and frame + 988 is passed to the
    // two middle callees, exactly as in the C.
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
    // FFI setup call with all four arguments forwarded:
    // the unsafe boundary. The chain binds each ext_ name
    // to the stock callee.
    unsafe {
        ext_082832d0(record, word1, word2, word3);
    }
    // Volatile record construction in the frame from the
    // source record's fields, in the C's order: the unsafe
    // boundary.
    unsafe {
        core::ptr::write_volatile(frame_ptr.add(996) as *mut u32, 0x08283941);
        core::ptr::write_volatile(
            frame_ptr.add(1004) as *mut u32,
            core::ptr::read_volatile(record.wrapping_add(8) as *const u32),
        );
        core::ptr::write_volatile(
            frame_ptr.add(1000) as *mut u16,
            core::ptr::read_volatile(record.wrapping_add(4) as *const u16),
        );
        core::ptr::write_volatile(
            frame_ptr.add(1012) as *mut u32,
            core::ptr::read_volatile(record.wrapping_add(12) as *const u32),
        );
    }
    let rec_addr = (frame_ptr as u32).wrapping_add(976).wrapping_add(0x0C);
    // FFI middle calls on the frame record, with the
    // source fields re-read as in the C: the unsafe
    // boundary.
    let norm = unsafe {
        ext_08283798(
            rec_addr,
            core::ptr::read_volatile(record as *const u32),
            6,
            core::ptr::read_volatile(record.wrapping_add(12) as *const u32),
        );
        ext_08283fe4(
            rec_addr,
            core::ptr::read_volatile(record as *const u32),
            6,
            core::ptr::read_volatile(record.wrapping_add(12) as *const u32),
        )
    };
    let normalised = if norm == 0x03FFFFF9 { 0 } else { norm };
    // Volatile park of the normalised result, the final
    // call, and the read-back: the unsafe boundary.
    unsafe {
        core::ptr::write_volatile(frame_ptr.add(980) as *mut u32, normalised);
        ext_082832ec(
            normalised,
            core::ptr::read_volatile(record as *const u32),
            6,
            0x03FFFFF9,
        );
        core::ptr::read_volatile(frame_ptr.add(980) as *const u32)
    }
}
