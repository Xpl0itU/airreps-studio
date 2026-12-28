//! S865 stock function at 0x0835833c — Rust port (Task IR)
//! of the Task IJ2 readability rewrite in
//! `src/app/0835/app_fn_0835833c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json). Rewritten to idiom
//! standard v2 under Task IV4: the standing port's single
//! function-wide unsafe block (its one axis-2 unjustified
//! block) is split — scoped volatile helpers for every
//! raw access, the frame zeroing as one scoped block,
//! FFI calls in their own scoped blocks, control flow
//! in safe code.

#![no_std]

extern "C" {
    fn ext_0834bc10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834c2fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e4e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e6f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e814(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835ea44(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Object offsets: the pointer word at +16, the bytes
// at +44/+46, the signed byte at +52, the byte at
// +347, and the halfword at +322.
const PTR_OFF_16: u32 = 16;
const BYTE_OFF_44: u32 = 44;
const BYTE_OFF_46: u32 = 46;
const SIGNED_OFF_52: u32 = 52;
const BYTE_OFF_347: u32 = 347;
const HALF_OFF_322: u32 = 322;
// Frame offsets: the block base and its slots.
const BLOCK_OFF: usize = 960;
const SLOT_OFF_964: usize = 964;
const CELL_OFF_976: usize = 976;
const WORD_OFF_992: usize = 992;
const HALF_OFF_996: usize = 996;
const WORD_OFF_1000: usize = 1000;
const HALF_OFF_1004: usize = 1004;
/// Only the first 1024 bytes of the frame are zeroed,
/// as in the C.
const ZERO_LEN: usize = 1024;

/// Volatile byte read at a raw address (the object's
/// bytes, read through the C's volatile discipline).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile signed byte read at a raw address.
#[inline(always)]
fn read_i8(addr: u32) -> i32 {
    unsafe { core::ptr::read_volatile(addr as *const i8) as i32 }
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

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile word read from the function's own frame at
/// a byte offset (the C's frame cell, read through its
/// volatile discipline).
#[inline(always)]
fn read_frame_u32(fp: *const u8, off: usize) -> u32 {
    unsafe { core::ptr::read_volatile(fp.add(off) as *const u32) }
}

/// Volatile word store into the function's own frame
/// at a byte offset.
#[inline(always)]
fn write_frame_u32(fp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(fp.add(off) as *mut u32, value) }
}

/// Volatile halfword store into the function's own
/// frame at a byte offset.
#[inline(always)]
fn write_frame_u16(fp: *mut u8, off: usize, value: u16) {
    unsafe { core::ptr::write_volatile(fp.add(off) as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_0835833c(obj: u32, _unused1: u32, a2: u32, _unused3: u32) -> u32 {
    // The C's frame is a static _frame[2048]; the port
    // uses the pilot's stack frame ([u32; 512] here,
    // first 1024 bytes zeroed with the C's volatile
    // loop) — the chain relativises frame addresses, as
    // for every other frame port in the pilot.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let fp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation.
    unsafe {
        let mut zp = fp;
        while zp < fp.add(ZERO_LEN) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let fb = (fp as u32).wrapping_add(BLOCK_OFF as u32);
    // The register-file values the C threads through
    // the body, carried in named locals.
    let mut state_0 = obj;
    let mut state_2 = a2;
    let mut state_3 = read_u8(obj.wrapping_add(BYTE_OFF_347));
    let enter = (state_3 != 0) || (read_i8(obj.wrapping_add(SIGNED_OFF_52)) < 0);
    if enter {
        let b46 = read_u8(obj.wrapping_add(BYTE_OFF_46));
        if b46 == 0 {
            return state_0;
        }
        let p16 = read_u32(obj.wrapping_add(PTR_OFF_16));
        let h10 = read_u16(p16.wrapping_add(10));
        write_frame_u32(fp, SLOT_OFF_964, b46);
        write_frame_u32(fp, BLOCK_OFF, read_u8(obj.wrapping_add(BYTE_OFF_44)));
        state_2 = read_u8(obj);
        // FFI call: its own scoped block.
        state_0 = unsafe { ext_0835e4e0(0x060CD8D9, 4, state_2, h10) };
        state_3 = h10;
    }
    let p16b = read_u32(obj.wrapping_add(PTR_OFF_16));
    // FFI calls: each is its own scoped block.
    state_0 = unsafe { ext_0835e814(p16b.wrapping_add(0x6C), fb.wrapping_add(8), state_2, state_3) };
    let self40 = obj.wrapping_add(0x40);
    state_0 = unsafe { ext_0835ea44(self40, fb.wrapping_add(8), fb.wrapping_add(16), state_3) };
    let cell = read_frame_u32(fp, CELL_OFF_976);
    if cell > 4 {
        return state_0;
    }
    if read_u8(obj.wrapping_add(BYTE_OFF_44)) != 0 {
        return state_0;
    }
    let p16c = read_u32(obj.wrapping_add(PTR_OFF_16));
    let w112 = read_u32(p16c.wrapping_add(112));
    let h108 = read_u16(p16c.wrapping_add(108));
    write_frame_u16(fp, HALF_OFF_996, h108 as u16);
    write_frame_u32(fp, WORD_OFF_992, w112);
    write_frame_u32(fp, WORD_OFF_1000, 2);
    write_frame_u16(fp, HALF_OFF_1004, 0x4E2);
    state_0 = unsafe { ext_0835ea44(self40, fb.wrapping_add(32), fb.wrapping_add(24), 0x4E2) };
    state_0 = unsafe { ext_0834bc10(read_u8(obj), fb.wrapping_add(32), fb.wrapping_add(24), 0x4E2) };
    write_frame_u32(fp, BLOCK_OFF, read_u8(obj));
    state_0 = unsafe { ext_0834c2fc(fb.wrapping_add(24), fb.wrapping_add(32), self40, fb.wrapping_add(40)) };
    state_0 = unsafe { ext_0835e6f4(0x82, obj.wrapping_add(80), self40, fb.wrapping_add(40)) };
    let h322 = read_u16(obj.wrapping_add(HALF_OFF_322));
    write_u8(obj.wrapping_add(BYTE_OFF_44), 1);
    if h322 > 1 {
        write_u8(obj.wrapping_add(BYTE_OFF_46), 1);
        return state_0;
    }
    if read_u8(obj.wrapping_add(1)) == 8 {
        write_u8(obj.wrapping_add(BYTE_OFF_46), 1);
    }
    state_0
}
