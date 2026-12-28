//! S865 stock function at 0x08266a08 — Rust port (Task IR),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/0826/app_fn_08266a08.c`.
//!
//! What it does (traced from the body): a one-shot init
//! guarded by the flag byte at 0x1424051A. It zeroes the
//! first 1024 bytes of its 2048-byte frame and parks both
//! input words at frame + 1008/+1012 (plain stores, as in
//! the C). If the flag is clear it runs a first callee on
//! frame + 1015; on success it sets the flag, publishes
//! the byte the callee left at frame + 1015 to the word at
//! 0x0428F000, and returns that byte. On callee failure it
//! runs a reporting callee instead. When the flag was
//! already set (or after the failure path), it returns the
//! word at 0x0428F000. Arguments 2 and 3 are unused.

#![no_std]

extern "C" {
    fn ext_081cf610(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08261b1c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08266a08(in_word0: u32, in_word1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // The C's _frame[2048] stack area ([u32; 512] here),
    // first 1024 bytes zeroed with the C's volatile loop.
    // The two frame slots at +1008/+1012 are plain
    // (non-volatile) in the original and stay plain here.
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
    // Plain frame stores of the input words, as in the C:
    // the unsafe boundary (raw frame slots).
    unsafe {
        core::ptr::write(frame_ptr.add(1008) as *mut u32, in_word0);
        core::ptr::write(frame_ptr.add(1012) as *mut u32, in_word1);
    }
    // Volatile read of the fixed flag byte: the unsafe
    // boundary.
    let flag = unsafe { core::ptr::read_volatile(0x1424051A as *const u8) } as u32;
    if flag == 0 {
        // FFI call on the frame byte: the unsafe boundary.
        // The chain binds each ext_ name to the stock callee.
        let init = unsafe { ext_081cf610(8, frame_ptr.add(1015) as u32, 1, flag) };
        if init == 0 {
            // Volatile flag set, publish of the frame byte
            // to the fixed word, and read-back: the unsafe
            // boundary.
            return unsafe {
                core::ptr::write_volatile(0x1424051A as *mut u8, 1);
                let frame_byte = core::ptr::read_volatile(frame_ptr.add(1015) as *const u8) as u32;
                core::ptr::write_volatile(0x0428F000 as *mut u32, frame_byte);
                core::ptr::read_volatile(frame_ptr.add(1015) as *const u8) as u32
            };
        }
        // FFI reporting call: the unsafe boundary.
        unsafe {
            ext_08261b1c(0x08329B3A, 0x60, 0x08329B7D, 0x08312F05);
        }
    }
    // Volatile read of the published word: the unsafe
    // boundary.
    unsafe { core::ptr::read_volatile(0x0428F000 as *const u32) }
}
