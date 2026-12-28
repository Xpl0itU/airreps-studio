//! S865 stock function at 0x0828f67c — Rust port (Task IR),
//! refactored under Task IV batch 2. Original: the Task IJ3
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

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828e7c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f420(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828f67c(obj: u32, value: u32, _unused2: u32, _unused3: u32) -> u32 {
    // The C's _frame[2048] stack area ([u32; 512] here),
    // first 1024 bytes zeroed with the C's volatile loop.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    // Volatile zeroing of the frame's first 1024 bytes,
    // the chain's frame model: the unsafe boundary.
    unsafe {
        let mut p = frame_ptr;
        while p < frame_ptr.add(1024) {
            core::ptr::write_volatile(p, 0);
            p = p.add(1);
        }
    }
    // Volatile guard-byte reads through the caller's
    // object: the unsafe boundary.
    let (byte45, byte41, byte65) = unsafe {
        (
            core::ptr::read_volatile(obj.wrapping_add(45) as *const u8) as u32,
            core::ptr::read_volatile(obj.wrapping_add(41) as *const u8) as u32,
            core::ptr::read_volatile(obj.wrapping_add(65) as *const u8) as u32,
        )
    };
    if byte45 != 1 || byte65 == 0 || (byte41 != 2 && byte41 != 4) {
        // FFI reject log call: the unsafe boundary. The
        // chain binds each ext_ name to the stock callee.
        unsafe {
            ext_081fc310(0x0830F7D5, 0x06035040, 3, byte45);
        }
        return 0x03FFFFF1;
    }
    if byte41 == 2 {
        // Volatile halfword copy into the object: the
        // unsafe boundary.
        unsafe {
            let half = core::ptr::read_volatile((0x14241904u32 + 8) as *const u16);
            core::ptr::write_volatile(obj.wrapping_add(66) as *mut u16, half);
        }
    }
    // Volatile record stores and the object's halfword
    // read: the unsafe boundary.
    unsafe {
        core::ptr::write_volatile(frame_ptr.add(996) as *mut u32, value);
        let half66 = core::ptr::read_volatile(obj.wrapping_add(66) as *const u16) as u32;
        core::ptr::write_volatile(frame_ptr.add(992) as *mut u32, half66);
    }
    // FFI log call and the volatile value store into the
    // object: the unsafe boundary.
    unsafe {
        ext_081fc310(0x0830F7D5, 0x06034FD4, 3, byte41);
        core::ptr::write_volatile(obj.wrapping_add(66) as *mut u16, value as u16);
    }
    // FFI middle call and the record's tail stores: the
    // unsafe boundary.
    unsafe {
        let produced = ext_0828e7c0(obj.wrapping_add(0x30), 0x06034FD4, 3, byte41);
        core::ptr::write_volatile(frame_ptr.add(1004), produced as u8);
        core::ptr::write_volatile(frame_ptr.add(1006) as *mut u16, value as u16);
    }
    let record_plus12 = (frame_ptr as u32).wrapping_add(992) + 12;
    // FFI final call: the unsafe boundary.
    unsafe { ext_0828f420(obj, 0xD, record_plus12, byte41) }
}
