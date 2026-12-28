//! S865 stock function at 0x081f67d4 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/081f/app_fn_081f67d4.c`.
//!
//! What it does (traced from the body): validates the
//! caller's record and builds a frame record at
//! frame + 944 of its 2048-byte frame (first 1024 bytes
//! zeroed). A setup callee runs on the record first. A null
//! record, a zero halfword at record + 5, or a halfword at
//! record + 8 of at most 8 each return 3. Otherwise a
//! middle callee consumes the record's fields at +11, +15
//! and +10, the frame record is filled from the record's
//! fields (+7 → frame + 956, +5 → +952, +4 → +948, the
//! middle result's byte at +972, +3 → +944, the second
//! argument at +960), and a final callee runs on the record
//! with the halfword at record + 1 and its result is
//! returned. The caller's fields sit at odd offsets, so
//! their loads use the unaligned forms, as in the port.
//! The third argument is unused.

#![no_std]

extern "C" {
    fn ext_081edbe2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f7592(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081f67d4(record: u32, word1: u32, _unused2: u32, ctx: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); the record at frame + 944
    // is passed to callees, exactly as in the C.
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
    let rec = (frame_ptr as u32).wrapping_add(944);
    // FFI setup call on the frame record: the unsafe
    // boundary. The chain binds each ext_ name to the stock
    // callee.
    unsafe {
        ext_082665c0(rec.wrapping_add(0x1C), 0, 0x21, ctx);
    }
    if record == 0 {
        return 3;
    }
    // Unaligned volatile field reads through the caller's
    // record (odd offsets, as in the C): the unsafe
    // boundary.
    let field5 = unsafe { core::ptr::read_unaligned(record.wrapping_add(5) as *const u16) } as u32;
    if field5 == 0 {
        return 3;
    }
    let field8 = unsafe { core::ptr::read_volatile(record.wrapping_add(8) as *const u16) } as u32;
    if field8 <= 8 {
        return 3;
    }
    // Unaligned/volatile field reads feeding the middle
    // call: the unsafe boundary.
    let (byte10, word15, word11) = unsafe {
        (
            core::ptr::read_volatile(record.wrapping_add(10) as *const u8) as u32,
            core::ptr::read_unaligned(record.wrapping_add(15) as *const u32),
            core::ptr::read_unaligned(record.wrapping_add(11) as *const u32),
        )
    };
    // FFI middle call: the unsafe boundary.
    let mid = unsafe { ext_081edbe2(rec.wrapping_add(0x1D), word11, word15, byte10) };
    // Volatile frame-record fill from the caller's fields,
    // in the C's store order: the unsafe boundary.
    unsafe {
        core::ptr::write_volatile(
            frame_ptr.add(956) as *mut u32,
            core::ptr::read_volatile(record.wrapping_add(7) as *const u8) as u32,
        );
        core::ptr::write_volatile(
            frame_ptr.add(952) as *mut u32,
            core::ptr::read_unaligned(record.wrapping_add(5) as *const u16) as u32,
        );
        core::ptr::write_volatile(
            frame_ptr.add(948) as *mut u32,
            core::ptr::read_volatile(record.wrapping_add(4) as *const u8) as u32,
        );
        core::ptr::write_volatile(frame_ptr.add(972) as *mut u8, mid as u8);
        core::ptr::write_volatile(
            frame_ptr.add(944) as *mut u32,
            core::ptr::read_volatile(record.wrapping_add(3) as *const u8) as u32,
        );
        core::ptr::write_volatile(frame_ptr.add(960) as *mut u32, word1);
    }
    // Unaligned field read and the final call: the unsafe
    // boundary.
    unsafe {
        let field1 = core::ptr::read_unaligned(record.wrapping_add(1) as *const u16) as u32;
        ext_081f7592(rec.wrapping_add(0x1C), 0x21, 2, field1)
    }
}
