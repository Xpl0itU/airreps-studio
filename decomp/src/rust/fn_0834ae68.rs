//! S865 stock function at 0x0834ae68 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/0834/app_fn_0834ae68.c`.
//!
//! What it does (traced from the body): zeroes the first
//! 1024 bytes of its 2048-byte frame, parks the first
//! argument at frame + 996, and runs a first callee with
//! all four arguments forwarded. Its result is parked at
//! frame + 1000 and a halfword at frame + 1004 is cleared.
//! A second callee then receives two frame addresses, the
//! reloaded parked argument, and a fixed status byte read
//! from 0x0402445C. If it returns zero, the word at
//! frame + 1008 is normalised in place (top nibble and
//! low two bits cleared, plus 4). The word at frame + 1008
//! is the return value.

#![no_std]

extern "C" {
    fn ext_0834ae10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e52c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0834ae68(word0: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    // The C's 2048-byte frame; frame + 1000 and frame +
    // 1008 are passed to the second callee, and the slot
    // at frame + 1008 is the return value.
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
    // Volatile park of the first argument in the frame:
    // the unsafe boundary.
    unsafe {
        core::ptr::write_volatile(frame_ptr.add(996) as *mut u32, word0);
    }
    // FFI call with all four arguments forwarded: the
    // unsafe boundary.
    let first_result = unsafe { ext_0835e52c(word0, word1, word2, word3) };
    // Volatile parks in the frame record: the unsafe
    // boundary.
    unsafe {
        core::ptr::write_volatile(frame_ptr.add(1004) as *mut u16, 0);
        core::ptr::write_volatile(frame_ptr.add(1000) as *mut u32, first_result);
    }
    // Volatile reads of the fixed status byte and the
    // parked argument: the unsafe boundary.
    let (status_byte, parked) = unsafe {
        (
            core::ptr::read_volatile(0x0402445C as *const u8) as u32,
            core::ptr::read_volatile(frame_ptr.add(996) as *const u32),
        )
    };
    // FFI call on the frame record: the unsafe boundary.
    let second_result = unsafe {
        ext_0834ae10(
            frame_addr.wrapping_add(992).wrapping_add(0x10),
            frame_addr.wrapping_add(992).wrapping_add(8),
            parked,
            status_byte,
        )
    };
    if second_result == 0 {
        // Volatile normalisation of the frame + 1008 slot
        // in place: the unsafe boundary.
        unsafe {
            let slot = core::ptr::read_volatile(frame_ptr.add(1008) as *const u32);
            let slot = ((slot & !0xF0000000) & !0x3) + 4;
            core::ptr::write_volatile(frame_ptr.add(1008) as *mut u32, slot);
        }
    }
    // Volatile read of the return slot: the unsafe
    // boundary.
    unsafe { core::ptr::read_volatile(frame_ptr.add(1008) as *const u32) }
}
