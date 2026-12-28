//! S865 stock function at 0x08308ad0 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0830/app_fn_08308ad0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — grows the buffer
//! described by the caller's struct (data pointer at
//! +52, size at +56, write cursor at +0, inline target
//! at +0x44). When the buffer is external, it is
//! doubled through the reallocation callee. When it
//! still points at the inline target, a fresh 0x400
//! block is allocated and its last three bytes are
//! seeded from the struct's bytes at +68..+70.

#![no_std]

extern "C" {
    fn ext_08309010(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309fc0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn grow_buffer__08308ad0(a0: u32, desc: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses over the
    // caller-supplied descriptor struct and its
    // buffer: the unsafe boundary (raw addresses of
    // unprovable extent).
    unsafe {
        let d = desc as *mut u8;
        let inline_target = desc.wrapping_add(0x44);
        let data = core::ptr::read_volatile(d.add(52) as *const u32);
        if data != inline_target {
            let size = core::ptr::read_volatile(d.add(56) as *const u32);
            let new_data = ext_08309fc0(a0, data, size << 1, inline_target);
            if new_data == 0 {
                return 0xFFFFFFFF;
            }
            core::ptr::write_volatile(d.add(52) as *mut u32, new_data);
            core::ptr::write_volatile(d.add(56) as *mut u32, size << 1);
            core::ptr::write_volatile(d as *mut u32, new_data.wrapping_add(size));
            return 0;
        }
        let fresh = ext_08309010(a0, 0x400, a2, inline_target);
        if fresh == 0 {
            return 0xFFFFFFFF;
        }
        core::ptr::write_volatile(d.add(56) as *mut u32, 0x400);
        core::ptr::write_volatile(d.add(52) as *mut u32, fresh);
        let f = fresh as *mut u8;
        for i in 0..3 {
            let byte = core::ptr::read_volatile(d.add(70 - i));
            core::ptr::write_volatile(f.add(1023 - i), byte);
        }
        core::ptr::write_volatile(d as *mut u32, fresh.wrapping_add(0x3FD));
        0
    }
}
