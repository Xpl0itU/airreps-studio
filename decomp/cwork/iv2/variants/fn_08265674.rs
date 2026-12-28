//! S865 stock function at 0x08265674 — Rust port (Task IR),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/0826/app_fn_08265674.c`.
//!
//! What it does (traced from the body): a one-shot init
//! guarded by the flag byte at 0x142404FC. It zeroes the
//! first 1024 bytes of its 2048-byte frame and clears the
//! byte at frame + 1015; if the flag is already set it
//! returns the flag's address. Otherwise it sets the flag,
//! parks 1 at frame + 1000, runs a first callee on the
//! frame record (frame + 1015, the flag value twice, and
//! the first argument), copies the byte the callee left at
//! frame + 1015 back into frame + 1000, and returns a
//! second callee's result. Arguments 1..3 are unused apart
//! from the forwarded first argument.

#![no_std]

extern "C" {
    fn ext_081f76f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08265674(value: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    const FLAG_ADDR: u32 = 0x142404FC;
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
        core::ptr::write_volatile(frame_ptr.add(1015) as *mut u8, 0);
    }
    // Volatile read of the fixed flag byte: the unsafe
    // boundary.
    let flag = unsafe { core::ptr::read_volatile(FLAG_ADDR as *const u8) } as u32;
    if flag != 0 {
        return FLAG_ADDR;
    }
    // Volatile flag set and frame park: the unsafe
    // boundary.
    unsafe {
        core::ptr::write_volatile(FLAG_ADDR as *mut u8, 1);
        core::ptr::write_volatile(frame_ptr.add(1000) as *mut u32, 1);
    }
    let record = frame_ptr.wrapping_add(1000) as u32;
    // FFI call on the frame record: the unsafe boundary.
    // The chain binds each ext_ name to the stock callee.
    let first_result = unsafe { ext_081f76f4(record.wrapping_add(0xF), flag, flag, value) };
    // Volatile copy of the callee's output byte back into
    // the frame record: the unsafe boundary.
    unsafe {
        let back = core::ptr::read_volatile(frame_ptr.add(1015) as *const u8) as u32;
        core::ptr::write_volatile(frame_ptr.add(1000) as *mut u32, back);
    }
    // FFI tail call: the unsafe boundary.
    unsafe { ext_08309260(0x083393F8, 0x060C15D8, 2, first_result) }
}
