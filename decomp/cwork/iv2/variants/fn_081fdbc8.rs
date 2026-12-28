//! S865 stock function at 0x081fdbc8 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ4
//! readability rewrite in `src/app/081f/app_fn_081fdbc8.c`.
//!
//! What it does (traced from the body): a two-mode worker
//! over a frame record at frame + 992 of its 2048-byte
//! frame (first 1024 bytes zeroed); every path returns 0.
//! The second argument is stored at frame + 992 and a
//! reporting callee runs with the mode. In mode 0, a lookup
//! callee's result is compared with the second argument's
//! low byte: equal takes a short two-call path; otherwise
//! the frame words at +1000/+1004 are cleared and a chain
//! of callees builds and forwards values through the
//! record at frame + 1000 (each result feeding the next
//! call's first slot). In mode 1, the low byte is stored
//! at frame + 1001, frame + 1000 is cleared, and three
//! callees run over the record. Other modes do nothing
//! after the reporting call. Arguments 2 and 3 are unused.

#![no_std]

extern "C" {
    fn ext_081f4a64(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ff7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c1e6(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821e998(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082219dc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08221a10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08221a30(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08221b50(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08221b84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082524b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08271488(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081fdbc8(mode: u32, value: u32, _unused2: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); the record at frame + 992
    // holds the second argument and frame + 1000 is passed
    // to callees on both working paths, as in the C.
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
    // Volatile store of the value and the reporting call:
    // the unsafe boundary. The chain binds each ext_ name
    // to the stock callee.
    let log_result = unsafe {
        core::ptr::write_volatile(frame_ptr.add(992) as *mut u32, value);
        ext_08309260(0x08338C50, 0x0605DD85, 2, mode)
    };
    let low = value & 0xFF;
    let record = (frame_ptr as u32).wrapping_add(992).wrapping_add(8);
    if mode == 0 {
        // FFI lookup call: the unsafe boundary.
        let looked = unsafe { ext_08221b84(log_result, 0x0605DD85, 2, mode) };
        if looked == low {
            // FFI short path: the unsafe boundary.
            unsafe {
                let stepped = ext_0821e998(looked, 0x0605DD85, 2, mode);
                ext_08271488(stepped, 0x0605DD85, 2, mode);
            }
            return 0;
        }
        // Volatile frame clears and the long chain, each
        // result feeding the next call: the unsafe boundary.
        unsafe {
            core::ptr::write_volatile(frame_ptr.add(1000) as *mut u32, 0);
            core::ptr::write_volatile(frame_ptr.add(1004) as *mut u16, 0u16);
            let first = ext_08221a30(looked, 0x0605DD85, 2, mode);
            let second = ext_08221b50(low, 0x0605DD85, 2, mode);
            let third = ext_0821e998(second, 0x0605DD85, 2, mode);
            ext_0820c1e6(record, third, 6, mode);
            let fourth = ext_082219dc(first, third, 6, mode);
            ext_08221a10(record, third, 6, mode);
            let fifth = ext_0821e998(fourth, third, 6, mode);
            ext_08271488(fifth, third, 6, mode);
        }
        return 0;
    }
    if mode == 1 {
        // Volatile frame byte stores and the mode-1 chain:
        // the unsafe boundary.
        unsafe {
            core::ptr::write_volatile(frame_ptr.add(1000), 0u8);
            core::ptr::write_volatile(frame_ptr.add(1001), low as u8);
            ext_081f4a64(0, 0x0605DD85, 2, mode);
            ext_082524b0(0xF8410003, record, 2, mode);
            ext_081ff7fc(0xF8410003, record, 2, mode);
        }
        return 0;
    }
    0
}
