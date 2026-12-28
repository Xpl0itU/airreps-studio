//! S865 stock function at 0x081cb26c — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ4
//! readability rewrite in `src/app/081c/app_fn_081cb26c.c`.
//!
//! What it does (traced from the body): iterates three
//! fixed table entries (index 0..3). For each entry whose
//! enable byte at 0x14209056 + i is nonzero, it reads the
//! entry's value byte from 0x0830C21C + i, stores the index
//! itself at 0x1420904C + i, rebuilds the two-word record
//! (2, 0) at frame + 992 of its 2048-byte frame (first
//! 1024 bytes zeroed), and runs four callees on the value
//! and the table addresses; the last callee's result — fed
//! the byte at 0x0830C23B + i — becomes the running result.
//! The return value is the last fired entry's result, or
//! the first argument when no entry fires. All four
//! arguments are otherwise unused (the C voids them; the
//! first survives only as the default return).

#![no_std]

extern "C" {
    fn ext_081cc530(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cc65c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ccc78(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309030(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081cb26c(default_result: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame; the two-word record at
    // frame + 992 is rebuilt per entry and passed to the
    // first per-entry callee.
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
    let mut result = default_result;
    for i in 0..3u32 {
        // Volatile read of the entry's enable byte: the
        // unsafe boundary.
        let enable = unsafe { core::ptr::read_volatile(0x14209056u32.wrapping_add(i) as *const u8) } as u32;
        if enable == 0 {
            continue;
        }
        // Volatile per-entry table reads, the index store,
        // and the frame record rebuild: the unsafe
        // boundary.
        let value = unsafe {
            let value = core::ptr::read_volatile(0x0830C21Cu32.wrapping_add(i) as *const u8) as u32;
            core::ptr::write_volatile(0x1420904Cu32.wrapping_add(i) as *mut u8, i as u8);
            core::ptr::write_volatile(frame_ptr.add(992), 0x02);
            core::ptr::write_volatile(frame_ptr.add(996) as *mut u32, 0);
            value
        };
        // FFI per-entry calls and the running-result call,
        // fed the entry's tail byte: the unsafe boundary.
        // The chain binds each ext_ name to the stock
        // callee.
        result = unsafe {
            ext_081cc65c(value, frame_addr.wrapping_add(992), enable, 0);
            ext_081cc530(value, 0x081CB2D5, 0x1420904Cu32.wrapping_add(i), 0);
            ext_08309030(value, 0x081CB2D5, 0x1420904Cu32.wrapping_add(i), 0);
            let tail = core::ptr::read_volatile(0x0830C23Bu32.wrapping_add(i) as *const u8) as u32;
            ext_081ccc78(tail, 0x081CB2D5, 0x1420904Cu32.wrapping_add(i), 0x0830C23B)
        };
    }
    result
}
