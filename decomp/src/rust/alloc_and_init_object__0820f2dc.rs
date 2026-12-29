//! S865 stock function at 0x0820f2dc — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/0820/app_fn_0820f2dc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: full (mechanics) — allocates an
//! object through the allocator callee and stores its
//! pointer through the out-pointer argument (a null
//! out-pointer, or a failed allocation, runs the
//! assert-style callee first). The object's pointer
//! is re-read from the out-pointer before every field
//! write, exactly as in the C: a byte 6 at +18 and a
//! five-entry function table at +32..+48. Returns the
//! object pointer, or the assert callee's result when
//! the allocation failed.

#![no_std]

extern "C" {
    fn ext_08221fd0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The byte field is at object + 18.
const BYTE_OFF_18: u32 = 18;
/// The five-entry function table starts at object + 32.
const TABLE_OFF_32: u32 = 32;

/// Volatile word read at a raw address (the
/// out-pointer cell, re-read before every field
/// write, as the C performs it).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// The current object pointer, re-read from the
/// out-pointer cell.
#[inline(always)]
fn load_obj(out_ptr: u32) -> u32 {
    read_u32(out_ptr)
}

#[no_mangle]
pub extern "C" fn alloc_and_init_object__0820f2dc(
    out_ptr: u32,
    fwd1: u32,
    fwd2: u32,
    fwd3: u32,
) -> u32 {
    if out_ptr == 0 {
        unsafe { ext_08267e20(0x0607341C + 0x51, 0x0607341C, 0xE0, fwd3) };
    }
    let obj = unsafe { ext_08221fd0(1, fwd1, fwd2, fwd3) };
    write_u32(out_ptr, obj);
    let mut ret = obj;
    if obj == 0 {
        ret = unsafe { ext_08267e20(0x06073471 + 0x51, 0x06073471, 0xE3, fwd3) };
    }
    // The C re-reads the object pointer from the
    // out-pointer before each field write, and stores
    // the five table entries as sequential statements
    // (Task NB-S3: the staged array + indexed loop form
    // cost +39 insns/case against this shape — the
    // array was built on the stack, then re-loaded per
    // iteration under loop-counter arithmetic).
    write_u8(load_obj(out_ptr).wrapping_add(BYTE_OFF_18), 6);
    write_u32(load_obj(out_ptr).wrapping_add(TABLE_OFF_32), 0x08210425);
    write_u32(load_obj(out_ptr).wrapping_add(TABLE_OFF_32 + 4), 0x08210379);
    write_u32(load_obj(out_ptr).wrapping_add(TABLE_OFF_32 + 8), 0x0820FC81);
    write_u32(load_obj(out_ptr).wrapping_add(TABLE_OFF_32 + 12), 0x0820FE65);
    write_u32(load_obj(out_ptr).wrapping_add(TABLE_OFF_32 + 16), 0x0820EED1);
    ret
}
