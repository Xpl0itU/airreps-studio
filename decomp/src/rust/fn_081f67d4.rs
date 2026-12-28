//! S865 stock function at 0x081f67d4 — Rust port (Task IR3),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ3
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
//! their loads use the unaligned forms: a genuine
//! unaligned access on a non-buffer object, kept per the
//! v2 standard. The third argument is unused.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081edbe2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f7592(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_byte(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[inline(always)]
fn read_halfword(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

#[inline(always)]
fn read_unaligned_halfword(addr: u32) -> u32 {
    unsafe { core::ptr::read_unaligned(addr as *const u16) as u32 }
}

#[inline(always)]
fn read_unaligned_word(addr: u32) -> u32 {
    unsafe { core::ptr::read_unaligned(addr as *const u32) }
}

#[inline(always)]
fn write_frame_word(frame: *mut u8, offset: usize, value: u32) {
    unsafe { core::ptr::write_volatile(frame.add(offset) as *mut u32, value) }
}

#[inline(always)]
fn write_frame_byte(frame: *mut u8, offset: usize, value: u8) {
    unsafe { core::ptr::write_volatile(frame.add(offset), value) }
}

#[no_mangle]
pub extern "C" fn fn_081f67d4(record: u32, word1: u32, _unused2: u32, ctx: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); the record at frame + 944
    // is passed to callees, exactly as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound raw
    // operation (the volatile byte loop the C uses; a
    // zeroed array literal is chain-refused).
    unsafe {
        let mut zp = frame_ptr;
        while zp < frame_ptr.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let rec = (frame_ptr as u32).wrapping_add(944);
    unsafe { ext_082665c0(rec.wrapping_add(0x1C), 0, 0x21, ctx) };
    if record == 0 {
        return 3;
    }
    if read_unaligned_halfword(record.wrapping_add(5)) == 0 {
        return 3;
    }
    if read_halfword(record.wrapping_add(8)) <= 8 {
        return 3;
    }
    let byte10 = read_byte(record.wrapping_add(10));
    let word15 = read_unaligned_word(record.wrapping_add(15));
    let word11 = read_unaligned_word(record.wrapping_add(11));
    let mid = unsafe { ext_081edbe2(rec.wrapping_add(0x1D), word11, word15, byte10) };
    // Frame record fill from the caller's fields, in the
    // C's store order.
    write_frame_word(frame_ptr, 956, read_byte(record.wrapping_add(7)));
    write_frame_word(frame_ptr, 952, read_unaligned_halfword(record.wrapping_add(5)));
    write_frame_word(frame_ptr, 948, read_byte(record.wrapping_add(4)));
    write_frame_byte(frame_ptr, 972, mid as u8);
    write_frame_word(frame_ptr, 944, read_byte(record.wrapping_add(3)));
    write_frame_word(frame_ptr, 960, word1);
    let field1 = read_unaligned_halfword(record.wrapping_add(1));
    unsafe { ext_081f7592(rec.wrapping_add(0x1C), 0x21, 2, field1) }
}
