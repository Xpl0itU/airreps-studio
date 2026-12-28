//! S865 stock function at 0x08240064 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0824/alloc_struct_install_handlers__08240064.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: full — allocates a 0x50-byte structure
//! through the first callee (a null result is returned
//! as-is), clears it through two further callees, and
//! installs the three handler entry points 0x0823FFF1,
//! 0x0823FF61 and 0x0823FF25 at +68/+72/+76 before
//! returning the structure.

#![no_std]

extern "C" {
    fn ext_0823fea8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308c90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309c20(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Structure size handed to the allocator and clearers.
const STRUCT_SIZE: u32 = 0x50;
// Handler slot offsets in the fresh structure.
const HANDLER_OFF_68: u32 = 68;
const HANDLER_OFF_72: u32 = 72;
const HANDLER_OFF_76: u32 = 76;

/// Volatile word store at a raw address (the fresh
/// structure is a raw address returned by the allocator
/// callee, so it cannot be a safe reference).
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn alloc_struct_install_handlers__08240064(
    _a0: u32,
    fwd1: u32,
    fwd2: u32,
    fwd3: u32,
) -> u32 {
    let v = unsafe { ext_08308c90(STRUCT_SIZE, fwd1, fwd2, fwd3) };
    if v == 0 {
        return v;
    }
    unsafe { ext_08309c20(v, 0, STRUCT_SIZE, fwd3) };
    unsafe { ext_0823fea8(v, 0, STRUCT_SIZE, fwd3) };
    write_u32(v.wrapping_add(HANDLER_OFF_68), 0x0823FFF1);
    write_u32(v.wrapping_add(HANDLER_OFF_72), 0x0823FF61);
    write_u32(v.wrapping_add(HANDLER_OFF_76), 0x0823FF25);
    v
}
