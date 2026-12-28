//! S865 stock function at 0x0828f67c — Rust port (Task IR),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ3
//! readability rewrite in `src/app/0828/app_fn_0828f67c.c`.
//!
//! What it does (traced from the body): validates the
//! caller's object by three bytes: byte +45 must be 1,
//! byte +65 nonzero, and byte +41 either 2 or 4; otherwise
//! it logs and returns 0x03FFFFF1. When byte +41 is 2, the
//! halfword at 0x14241904 + 8 is first copied into the
//! object at +66. It then builds a record at frame + 992
//! of its 2048-byte frame (first 1024 bytes zeroed): the
//! value argument at +996, the object's halfword at +66 at
//! +992, a callee's result byte at +1004 and the value as a
//! halfword at +1006 — writing the value into the object at
//! +66 between the record stores — and a final callee runs
//! on the object with the record address + 12 and its
//! result is returned. Arguments 2 and 3 are unused.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828e7c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f420(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_byte(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[inline(always)]
fn read_halfword(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

#[inline(always)]
fn write_halfword(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

#[inline(always)]
fn write_frame_word(frame: *mut u8, offset: usize, value: u32) {
    unsafe { core::ptr::write_volatile(frame.add(offset) as *mut u32, value) }
}

#[inline(always)]
fn write_frame_byte(frame: *mut u8, offset: usize, value: u8) {
    unsafe { core::ptr::write_volatile(frame.add(offset), value) }
}

#[inline(always)]
fn write_frame_halfword(frame: *mut u8, offset: usize, value: u16) {
    unsafe { core::ptr::write_volatile(frame.add(offset) as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_0828f67c(obj: u32, value: u32, _unused2: u32, _unused3: u32) -> u32 {
    // The C's _frame[2048] stack area ([u32; 512] here),
    // first 1024 bytes zeroed with the C's volatile loop.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound raw
    // operation (the volatile byte loop the C uses; a
    // zeroed array literal is chain-refused).
    unsafe {
        let mut p = frame_ptr;
        while p < frame_ptr.add(1024) {
            core::ptr::write_volatile(p, 0);
            p = p.add(1);
        }
    }
    let byte45 = read_byte(obj.wrapping_add(45));
    let byte41 = read_byte(obj.wrapping_add(41));
    let byte65 = read_byte(obj.wrapping_add(65));
    if byte45 != 1 || byte65 == 0 || (byte41 != 2 && byte41 != 4) {
        unsafe { ext_081fc310(0x0830F7D5, 0x06035040, 3, byte45) };
        return 0x03FFFFF1;
    }
    if byte41 == 2 {
        let half = read_halfword(0x14241904 + 8);
        write_halfword(obj.wrapping_add(66), half);
    }
    write_frame_word(frame_ptr, 996, value);
    let half66 = read_halfword(obj.wrapping_add(66)) as u32;
    write_frame_word(frame_ptr, 992, half66);
    unsafe { ext_081fc310(0x0830F7D5, 0x06034FD4, 3, byte41) };
    write_halfword(obj.wrapping_add(66), value as u16);
    let produced = unsafe { ext_0828e7c0(obj.wrapping_add(0x30), 0x06034FD4, 3, byte41) };
    write_frame_byte(frame_ptr, 1004, produced as u8);
    write_frame_halfword(frame_ptr, 1006, value as u16);
    let record_plus12 = (frame_ptr as u32).wrapping_add(992) + 12;
    unsafe { ext_0828f420(obj, 0xD, record_plus12, byte41) }
}
