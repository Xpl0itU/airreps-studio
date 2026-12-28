//! S865 stock function at 0x082e5cb0 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/082e/app_fn_082e5cb0.c`, restated to the
//! Task IX idiom standard v2: all volatile accesses go
//! through three scoped helpers, and the allocated
//! object's proven field layout (u8 at 0, u32 at 4, u8
//! at 8, u32 at 12, u32 at 16, u8 at 20, u16 at 22, u8
//! at 24, u32 at 28) is a named `#[repr(C)]` struct.
//! Field loads are reloaded at exactly the points the C
//! reloads them (the duplicated nibble-clear below is
//! the C's own duplication, preserved). Behaviour
//! transcribed statement by statement from the shipped
//! port; proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IX /
//! adjudication-ix.json).

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082e5c78(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309900(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083099b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309bb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const BASE: u32 = 0x04026C30;
const HWREG: u32 = 0xB0010000;
const CALLBACK_AT_12: u32 = 0x082E5495;

/// The allocated object's field layout, proven by this
/// function's own access pattern. Field names are
/// mechanical (offset + width); roles are unestablished.
#[repr(C)]
struct AObj {
    byte_at_0: u8,
    _pad_1: [u8; 3],
    word_at_4: u32,
    byte_at_8: u8,
    _pad_9: [u8; 3],
    word_at_12: u32,
    word_at_16: u32,
    byte_at_20: u8,
    _pad_21: u8,
    half_at_22: u16,
    byte_at_24: u8,
    _pad_25: [u8; 3],
    word_at_28: u32,
}

#[inline(always)]
fn vread8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[inline(always)]
fn vread16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

#[inline(always)]
fn vread32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[inline(always)]
fn vwrite8(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value as u8) }
}

#[inline(always)]
fn vwrite16(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value as u16) }
}

#[inline(always)]
fn vwrite32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_082e5cb0(hdr_base: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    let hdr = hdr_base.wrapping_add(vread16(hdr_base));
    let a_obj = unsafe { ext_08309bb0(0x30, 1, a2, a3) };
    vwrite32(BASE + 2944, a_obj);
    let a = a_obj as *mut AObj;
    let b_obj = unsafe { ext_083099b0(0x20, 1, a2, BASE) };
    unsafe {
        core::ptr::write_volatile(core::ptr::addr_of_mut!((*a).word_at_4), b_obj);
        core::ptr::write_volatile(core::ptr::addr_of_mut!((*a).word_at_12), CALLBACK_AT_12);
    }
    let c_obj = unsafe { ext_08309bb0(0x11, 1, a2, BASE) };
    unsafe {
        core::ptr::write_volatile(core::ptr::addr_of_mut!((*a).word_at_16), c_obj);
    }
    let last = unsafe { ext_08309de0(c_obj, hdr, 0x11, BASE) };
    if b_obj == 0 {
        return last;
    }
    let mut p12 = vread32(b_obj + 12);
    let mut mb = vread8(p12 + 11) & !0xF0;
    vwrite8(p12 + 11, mb);
    p12 = vread32(b_obj + 12);
    mb = vread8(p12 + 11) & !0xF0;
    vwrite8(p12 + 11, mb);
    let d_obj = vread32(b_obj + 16);
    unsafe {
        core::ptr::write_volatile(core::ptr::addr_of_mut!((*a).word_at_12), CALLBACK_AT_12);
        core::ptr::write_volatile(core::ptr::addr_of_mut!((*a).byte_at_0), 1);
        core::ptr::write_volatile(core::ptr::addr_of_mut!((*a).byte_at_8), 0);
    }
    let b3 = vread8(hdr + 3);
    let b4 = vread8(hdr + 4);
    let sel = unsafe { ext_082e5c78(b4, b3.wrapping_add(1) & 0xFF, mb, p12) };
    unsafe {
        core::ptr::write_volatile(core::ptr::addr_of_mut!((*a).byte_at_24), sel as u8);
    }
    let cfg = vread32(HWREG + 268);
    unsafe {
        core::ptr::write_volatile(
            core::ptr::addr_of_mut!((*a).word_at_28),
            (cfg & !3).wrapping_add(8),
        );
    }
    let w8 = vread32(hdr + 8);
    vwrite32(d_obj, w8);
    unsafe {
        ext_08309de0(d_obj.wrapping_add(4), hdr.wrapping_add(12), 3, w8);
        ext_082665c0(d_obj.wrapping_add(12), 0xFF, 5, w8);
    }
    let b7 = vread8(d_obj + 7);
    vwrite8(d_obj + 7, b7 & !1);
    p12 = vread32(b_obj + 12);
    let h3 = vread8(hdr + 3);
    let mut bf = vread8(p12 + 8);
    bf = (bf & !1) | (h3 & 1);
    vwrite8(p12 + 8, bf);
    p12 = vread32(b_obj + 12);
    let bb = vread8(p12 + 8);
    let mode = if (bb & 1) != 0 { 2 } else { 1 };
    unsafe {
        ext_08309900(mode, mode, bf, bb << 31);
    }
    vwrite8(HWREG + 1672, 1);
    vwrite8(HWREG + 1664, 1);
    vwrite8(HWREG + 1665, 0);
    let e_obj = unsafe { ext_08309bb0(0x14, 1, bf, 0) };
    vwrite16(e_obj, 0x14);
    vwrite16(e_obj + 14, vread8(hdr + 4));
    let b5 = vread8(hdr + 5);
    vwrite8(e_obj + 12, b5);
    vwrite8(e_obj + 11, b5 | !0x7F);
    p12 = vread32(b_obj + 12);
    vwrite32(p12 + 4, e_obj);
    let hw = vread16(hdr + 15);
    let clz = if hw != 0 { hw.leading_zeros() } else { 32 };
    unsafe {
        core::ptr::write_volatile(core::ptr::addr_of_mut!((*a).byte_at_20), (clz >> 5) as u8);
        core::ptr::write_volatile(core::ptr::addr_of_mut!((*a).half_at_22), vread16(hdr + 15) as u16);
    }
    e_obj
}
