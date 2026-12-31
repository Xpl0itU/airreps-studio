//! S865 stock function at 0x08308ad0 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0830/app_fn_08308ad0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers with named offsets, FFI calls in their own
//! scoped blocks, control flow in safe code).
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
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309fc0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The descriptor's field offsets: the write cursor at
// +0, the data pointer, the size, and the inline
// target.
const DATA_OFF_52: u32 = 52;
const SIZE_OFF_56: u32 = 56;
const INLINE_OFF_68: u32 = 0x44;
/// The fresh block's size.
const FRESH_LEN: u32 = 0x400;

/// Volatile word read at a raw address (the caller's
/// descriptor, read through the C's volatile
/// discipline).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn grow_buffer__08308ad0(ctx0: u32, desc: u32, fwd2: u32, _unused3: u32) -> u32 {
    let inline_target = desc.wrapping_add(INLINE_OFF_68);
    let data = read_u32(desc.wrapping_add(DATA_OFF_52));
    if data != inline_target {
        let size = read_u32(desc.wrapping_add(SIZE_OFF_56));
        // FFI call: the unsafe boundary.
        let new_data = unsafe { ext_08309fc0(ctx0, data, size << 1, inline_target) };
        if new_data == 0 {
            return 0xFFFFFFFF;
        }
        // OC fix (NX R3 F12): stock calls thunk 0x08309DE0
        // (new + size, new, size, inline_target) between
        // the realloc call and the descriptor stores,
        // copying the first half into the grown second
        // half. FFI call: the unsafe boundary.
        unsafe {
            ext_08309de0(
                new_data.wrapping_add(size),
                new_data,
                size,
                inline_target,
            )
        };
        write_u32(desc.wrapping_add(DATA_OFF_52), new_data);
        write_u32(desc.wrapping_add(SIZE_OFF_56), size << 1);
        write_u32(desc, new_data.wrapping_add(size));
        return 0;
    }
    // FFI call: the unsafe boundary.
    let fresh = unsafe { ext_08309010(ctx0, FRESH_LEN, fwd2, inline_target) };
    if fresh == 0 {
        return 0xFFFFFFFF;
    }
    write_u32(desc.wrapping_add(SIZE_OFF_56), FRESH_LEN);
    write_u32(desc.wrapping_add(DATA_OFF_52), fresh);
    // The fresh block's last three bytes are seeded
    // from the descriptor's bytes at +70, +69, +68, in
    // that order, as in the C.
    for i in 0..3u32 {
        let byte = read_u8(desc.wrapping_add(70 - i));
        write_u8(fresh.wrapping_add(1023 - i), byte);
    }
    write_u32(desc, fresh.wrapping_add(0x3FD));
    0
}
