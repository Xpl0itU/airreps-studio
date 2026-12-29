//! S865 stock function at 0x082dd6a0 — Rust port (Task IR2)
//! of the Task IJ readability rewrite in
//! `src/app/082d/app_fn_082dd6a0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The two walked record bases and their strides: the
/// record pointer advances by 0x64 and the source
/// pointer by 0x170 per step, three steps.
const REC_BASE: u32 = 0x14245928;
const SRC_BASE: u32 = 0x04028204;
const REC_STRIDE: u32 = 0x64;
const SRC_STRIDE: u32 = 0x170;
const STEPS: u32 = 3;
/// Source offsets (bytes): the gate byte at +1, the
/// byte at +0, the word at +16 and the halfword at
/// +136.
const SRC_OFF_BYTE_1: u32 = 1;
const SRC_OFF_BYTE_0: u32 = 0;
const SRC_OFF_WORD_16: u32 = 16;
const SRC_OFF_HALF_136: u32 = 136;
/// Record offsets (bytes): the byte at +40, the
/// halfword at +26, the halfword at +78 and the byte
/// at +21; the callee-facing fields at +0x28/+0x1A/
/// +0x44.
const REC_OFF_BYTE_40: u32 = 40;
const REC_OFF_HALF_26: u32 = 26;
const REC_OFF_HALF_78: u32 = 78;
const REC_OFF_BYTE_21: u32 = 21;
const REC_OFF_FIELD_28: u32 = 0x28;
const REC_OFF_FIELD_1A: u32 = 0x1A;
const REC_OFF_FIELD_44: u32 = 0x44;

/// Volatile byte read at a raw address (the two walked
/// records are raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte write at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn fn_082dd6a0(seed_ret: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let mut last = seed_ret;
    let mut rec: u32 = REC_BASE;
    let mut src: u32 = SRC_BASE;
    for _ in 0..STEPS {
        let b1 = read_u8(src.wrapping_add(SRC_OFF_BYTE_1));
        if b1 & 9 != 0 {
            let b0 = read_u8(src.wrapping_add(SRC_OFF_BYTE_0));
            let d = b0.wrapping_sub(5) & 0xFF;
            let b40 = read_u8(rec.wrapping_add(REC_OFF_BYTE_40));
            if b40 != 0 {
                // FFI calls: each is its own scoped block.
                last = unsafe { ext_081fd344(1, 0x060CF846, 8, d) };
                last = unsafe { ext_082665c0(rec.wrapping_add(REC_OFF_FIELD_28), 0, 0x18, d) };
            }
            let h26 = read_u16(rec.wrapping_add(REC_OFF_HALF_26));
            if h26 != 0 {
                let p16 = read_u32(src.wrapping_add(SRC_OFF_WORD_16));
                if p16 != 0 {
                    let h136 = read_u16(src.wrapping_add(SRC_OFF_HALF_136));
                    if h136 == 0 {
                        // FFI calls: each is its own scoped block.
                        last = unsafe { ext_081fd344(1, 0x060CF8CB, 7, d) };
                        last = unsafe { ext_082665c0(rec.wrapping_add(REC_OFF_FIELD_1A), h136, 8, d) };
                    }
                }
            }
            let h78 = read_u16(rec.wrapping_add(REC_OFF_HALF_78));
            if h78 != 0 {
                // FFI calls: each is its own scoped block.
                last = unsafe { ext_081fd344(1, 0x060CF928, 10, d) };
                last = unsafe { ext_082665c0(rec.wrapping_add(REC_OFF_FIELD_44), 0, 0x20, d) };
            }
            let b21 = read_u8(rec.wrapping_add(REC_OFF_BYTE_21));
            if b21 != 0 {
                // FFI call in its own scoped block.
                last = unsafe { ext_081fd344(1, 0x060CF9DF, 3, d) };
                write_u8(rec.wrapping_add(REC_OFF_BYTE_21), 0);
            }
        }
        rec = rec.wrapping_add(REC_STRIDE);
        src = src.wrapping_add(SRC_STRIDE);
    }
    last
}
