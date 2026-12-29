//! S865 stock function at 0x08275d20 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ2
//! readability rewrite in `src/app/0827/app_fn_08275d20.c`.
//!
//! What it does (traced from the body): parks the four
//! arguments in a frame's payload slots at
//! +1000..+1012 (frame first 1024 bytes volatile-zeroed;
//! the +1012 slot is written twice, the second store
//! overwriting it with the first argument), then runs a
//! lookup callee. The reloaded +1012 slot is the object
//! the lookup worked on; if the lookup returned nonzero,
//! the word at that pointer becomes the inner object and
//! its byte at +10 is set. The payload slot +1000 is
//! overwritten with the inner object and a log callee runs
//! with the tracked argument triple. A null inner object
//! returns 0x10000004. Otherwise, if the inner object's
//! byte at +25 is nonzero, the payload is rewritten and
//! the second log callee replaces the tracked triple;
//! finally the bytes at inner +25/+26 are set to 5 and
//! 0x13, a forwarding callee receives the tracked triple,
//! and the function returns 0. The tracked triple models
//! the argument registers the C rewrite tracks explicitly
//! (log_tag/log_id/log_count here).

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc33c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08274ef8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08275c34(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU frame-model fix: the frame is a stack
// local (MaybeUninit, initialised by the entry's
// volatile zeroing) rather than a static, so this
// object carries no .bss section.

// The frame's slots at +1000.. are the log calls'
// stack-passed payload area (the frame is the C's
// function-local static working buffer).

#[no_mangle]
pub extern "C" fn fn_08275d20(word0: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    // Volatile zeroing of the frame's first 1024
    // bytes, as in the C: the unsafe boundary.
    unsafe {
        let mut zp = frame_ptr;
        while zp < frame_ptr.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    // Volatile payload stores of the four arguments, in
    // the C's order (the +1012 slot takes word3, then
    // word0): the unsafe boundary.
    unsafe {
        core::ptr::write_volatile(frame_ptr.add(1000) as *mut u32, word0);
        core::ptr::write_volatile(frame_ptr.add(1004) as *mut u32, word1);
        core::ptr::write_volatile(frame_ptr.add(1008) as *mut u32, word2);
        // MS2 dead-work removal (LX §3.4 precedent):
        // the C's first +1012 store (word3) is
        // overwritten by the next store before any
        // read or callee; only the second store is
        // observable.
        core::ptr::write_volatile(frame_ptr.add(1012) as *mut u32, word0);
    }
    // FFI lookup call: the unsafe boundary. The chain binds
    // each ext_ name to the stock callee.
    let found = unsafe { ext_08274ef8(word0, word1, word2, word3) };
    // Volatile reload of the payload object slot: the
    // unsafe boundary.
    let object = unsafe { core::ptr::read_volatile(frame_ptr.add(1012) as *const u32) };
    // Volatile dereference of the lookup result: the
    // unsafe boundary.
    let inner = unsafe {
        if found != 0 {
            let inner = core::ptr::read_volatile(found as *const u32);
            core::ptr::write_volatile(found.wrapping_add(10) as *mut u8, 1u8);
            inner
        } else {
            0
        }
    };
    // Volatile payload store of the inner object and the
    // first log call: the unsafe boundary.
    let (mut log_tag, mut log_id, mut log_count) = unsafe {
        core::ptr::write_volatile(frame_ptr.add(1000) as *mut u32, inner);
        let tag = ext_081fc2e4(0x0830F803, 0x0604BE7B, 2, object);
        (tag, 0x0604BE7Bu32, 2u32)
    };
    if inner == 0 {
        return 0x10000004;
    }
    // Volatile read of the inner object's flag byte: the
    // unsafe boundary.
    let flag = unsafe { core::ptr::read_volatile(inner.wrapping_add(25) as *const u8) } as u32;
    if flag != 0 {
        // Volatile payload rewrite and the second log
        // call, replacing the tracked triple: the unsafe
        // boundary.
        let second = unsafe {
            core::ptr::write_volatile(frame_ptr.add(1000) as *mut u32, flag);
            core::ptr::write_volatile(frame_ptr.add(1004) as *mut u32, 5);
            ext_081fc33c(0x0830F803, 0x0604BE25, 3, inner)
        };
        log_tag = second;
        log_id = 0x0604BE25;
        log_count = 3;
    }
    // Volatile byte stores into the inner object and the
    // forwarding call with the tracked triple: the unsafe
    // boundary.
    unsafe {
        core::ptr::write_volatile(inner.wrapping_add(25) as *mut u8, 5u8);
        core::ptr::write_volatile(inner.wrapping_add(26) as *mut u8, 0x13u8);
        ext_08275c34(log_tag, log_id, log_count, 0x13);
    }
    0
}
