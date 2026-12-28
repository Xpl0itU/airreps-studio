//! S865 stock function at 0x08294a64 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/0829/app_fn_08294a64.c`. Behaviour transcribed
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
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082824b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08285ea8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082943e8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Object offsets: the word at +8, the flag byte at
// +13 and the word cleared at +4.
const WORD_OFF_8: u32 = 8;
const FLAG_OFF_13: u32 = 13;
const CLEAR_OFF_4: u32 = 4;
// Frame offsets: the record base and its word slots.
const REC_OFF: usize = 976;
const SLOT_OFF_984: usize = 984;
const SLOT_OFF_988: usize = 988;
const SLOT_OFF_992: usize = 992;
const SLOT_OFF_996: usize = 996;
/// Only the first 1024 bytes of the frame are zeroed,
/// as in the C.
const ZERO_LEN: usize = 1024;

/// Volatile byte read at a raw address (the object's
/// flag byte, read through the C's volatile
/// discipline).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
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

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile word store into the function's own frame
/// at a byte offset (the C's frame slots, written
/// through its volatile discipline).
#[inline(always)]
fn write_frame_u32(fp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(fp.add(off) as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_08294a64(obj: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // The C's _frame[2048] stack area ([u32; 512] here).
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let fp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (first 1024 bytes, as in the C).
    unsafe {
        let mut p = fp;
        while p < fp.add(ZERO_LEN) {
            core::ptr::write_volatile(p, 0);
            p = p.add(1);
        }
    }
    let frame_addr = fp as u32;
    let d = obj.wrapping_sub(0x1C);
    // FFI calls: each is its own scoped block.
    unsafe { ext_081fc2e4(0x0830F7C8, 0x0602A368, 1, d) };
    if d == 0 {
        unsafe { ext_081fc7fc(0, 0x060E2AE5 + 0x4E, 0x060E2AE5, 0x2DA) };
    }
    let s = unsafe { ext_08285ea8(d, 0x0602A368, 1, d) };
    let b13 = read_u8(obj.wrapping_add(FLAG_OFF_13));
    write_frame_u32(fp, SLOT_OFF_984, 0);
    write_frame_u32(fp, SLOT_OFF_988, 0);
    write_frame_u32(fp, SLOT_OFF_992, 0);
    write_frame_u32(fp, SLOT_OFF_996, 0);
    let rec = frame_addr.wrapping_add(REC_OFF as u32).wrapping_add(8);
    let mut arg3 = b13;
    if (b13 & 2) != 0 {
        let w8 = read_u32(obj.wrapping_add(WORD_OFF_8));
        unsafe { ext_08283798(rec, w8.wrapping_add(3), 0x10, b13) };
        let w8b = read_u32(obj.wrapping_add(WORD_OFF_8));
        unsafe { ext_082824b0(0, w8b, 0x0832E1EF, 0x2E1) };
        let b13b = read_u8(obj.wrapping_add(FLAG_OFF_13));
        write_u32(obj.wrapping_add(WORD_OFF_8), 0);
        arg3 = b13b & !2;
        write_u8(obj.wrapping_add(FLAG_OFF_13), arg3 as u8);
    } else {
        let w8 = read_u32(obj.wrapping_add(WORD_OFF_8));
        unsafe { ext_08283798(rec, w8, 0x10, b13) };
    }
    write_frame_u32(fp, REC_OFF, s);
    write_frame_u32(fp, REC_OFF + 4, rec);
    let u = unsafe { ext_082943e8(d, 1, frame_addr.wrapping_add(REC_OFF as u32), arg3) };
    if u == 0 {
        write_u32(obj.wrapping_add(CLEAR_OFF_4), 0);
    }
    unsafe { ext_081fc2e4(0x0830F7C8, 0x0602A331, 1, u) };
    u
}
