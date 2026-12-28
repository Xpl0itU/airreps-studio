//! S865 stock function at 0x08258c10 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ2
//! readability rewrite in `src/app/0825/app_fn_08258c10.c`.
//!
//! What it does (traced from the body): builds a record in
//! a function-local frame (the C's static working buffer,
//! stack-resident since the Task JU frame-model fix; the
//! first 1024 bytes are zeroed on entry). It
//! clears the word at frame + 1012, parks the second
//! argument at frame + 1004, and stores the first
//! argument's low byte both to the fixed address 0x1423B204
//! and to frame + 1011. Two callees run on pointers into
//! the record at frame + 992 (+0x13 and +0x14), the word
//! the callees left at frame + 1012 is copied to
//! frame + 992, and a reporting callee receives the word
//! at frame + 1004. The return value is 1; the third
//! argument is unused and the fourth is the context
//! forwarded to the first two callees.

#![no_std]

extern "C" {
    fn ext_081e640c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a0c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C's frame is a function-local static working
// buffer: pointers into it are passed to both callees
// and its cells are reloaded afterwards, exactly as in
// the C. Task JU frame-model fix: the buffer is a
// stack local (MaybeUninit, initialised by the volatile
// zeroing below) instead of a static, so the object
// carries no .bss section. Every slot this function or
// its callees touch sits in the zeroed first 1024
// bytes and is written before it is read within the
// call, so the static's cross-call persistence of the
// upper half was never observable here.

#[no_mangle]
pub extern "C" fn fn_08258c10(tag_word: u32, stored_word: u32, _unused2: u32, ctx: u32) -> u32 {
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
    let frame_addr = frame_ptr as u32;
    // Volatile record stores in the frame and to the fixed
    // address, in the C's order: the unsafe boundary.
    unsafe {
        core::ptr::write_volatile(frame_ptr.add(1012) as *mut u32, 0);
        core::ptr::write_volatile(frame_ptr.add(1004) as *mut u32, stored_word);
        core::ptr::write_volatile(0x1423B204 as *mut u8, tag_word as u8);
        core::ptr::write_volatile(frame_ptr.add(1011) as *mut u8, tag_word as u8);
    }
    // FFI calls on the frame record: the unsafe boundary.
    // The chain binds each ext_ name to the stock callee.
    unsafe {
        ext_081e640c(0xF333, frame_addr.wrapping_add(992).wrapping_add(0x13), 1, ctx);
        ext_0830a0c0(1, frame_addr.wrapping_add(992).wrapping_add(0x14), 1, ctx);
    }
    // Volatile reload of the callee's result cell into the
    // record head: the unsafe boundary.
    unsafe {
        let cell = core::ptr::read_volatile(frame_ptr.add(1012) as *const u32);
        core::ptr::write_volatile(frame_ptr.add(992) as *mut u32, cell);
    }
    // Volatile reload of the parked word and the reporting
    // call: the unsafe boundary.
    unsafe {
        let tail = core::ptr::read_volatile(frame_ptr.add(1004) as *const u32);
        ext_08309260(0x08339008, 0x060B4A4E, 2, tail);
    }
    1
}
