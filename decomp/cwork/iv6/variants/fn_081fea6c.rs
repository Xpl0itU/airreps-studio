//! S865 stock function at 0x081fea6c — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/081f/app_fn_081fea6c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).

#![no_std]

extern "C" {
    fn ext_081fd5b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fea68(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fec5c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081feca4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fed7c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ff084(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820204c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c1e6(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c1fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821f908(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08221220(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08275060(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed cell receiving the second argument at entry.
const ARG_CELL: u32 = 0x14231F40;
/// Frame offsets (bytes): the saved word at +984 and
/// the record built at +992 (word at +992, halfword at
/// +996).
const FRAME_OFF_WORD_984: u32 = 984;
const FRAME_OFF_RECORD: u32 = 992;
const FRAME_OFF_HALF_996: u32 = 996;
/// Object offsets (bytes): the byte at +18 and the
/// flag byte at +36; the callee-facing field run at
/// +0xC.
const OBJ_OFF_FIELD_0C: u32 = 0xC;
const OBJ_OFF_BYTE_18: u32 = 18;
const OBJ_OFF_FLAG_36: u32 = 36;

/// Volatile byte read at a raw address (the caller
/// objects are raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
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

/// Volatile word write at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Zero the frame's first 1024 bytes, as in the C (the
/// frame is the chain's frame model; one scoped block).
#[inline(always)]
fn zero_frame(bp: *mut u8) {
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
}

/// Volatile word write into the frame at a byte offset.
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: u32, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize) as *mut u32, value) }
}

/// Volatile halfword write into the frame at a byte
/// offset.
#[inline(always)]
fn frame_write_u16(bp: *mut u8, off: u32, value: u16) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize) as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_081fea6c(obj_in: u32, ctx: u32, fwd2: u32, fwd3: u32) -> u32 {
    // The C's 2048-byte frame; the word at frame + 984
    // and the record built at frame + 992 are visible to
    // callees, exactly as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    zero_frame(bp);
    let frame_addr = bp as u32;
    write_u32(ARG_CELL, ctx);
    // FFI calls: each is its own scoped block.
    let o = unsafe { ext_081fd5b8(obj_in, ctx, fwd2, fwd3) };
    let w4 = read_u32(o.wrapping_add(4));
    frame_write_u32(bp, FRAME_OFF_WORD_984, w4);
    unsafe { ext_08309260(0x08338C50, 0x0605EEF6, 2, ctx) };
    let u = unsafe { ext_0821f908(obj_in, ctx, 2, ctx) };
    let v = unsafe { ext_0820204c(u, ctx, 2, ctx) };
    if v != 2 {
        let w = unsafe { ext_08221220(v, ctx, 2, ctx) };
        if w == 0 {
            return 0xD;
        }
    }
    let mut obj = unsafe { ext_081fed7c(1, obj_in, 2, ctx) };
    let mut arg2: u32 = 2;
    let mut arg3: u32 = ctx;
    if obj == 0 {
        frame_write_u32(bp, FRAME_OFF_RECORD, 0);
        frame_write_u16(bp, FRAME_OFF_HALF_996, 0);
        obj = unsafe { ext_081fed7c(1, frame_addr.wrapping_add(FRAME_OFF_RECORD), 2, ctx) };
        if obj == 0 {
            obj = unsafe { ext_081feca4(0, frame_addr.wrapping_add(FRAME_OFF_RECORD), 2, ctx) };
            if obj == 0 {
                return 0xD;
            }
            // FFI calls: each is its own scoped block.
            unsafe { ext_08309260(0x08338C50, 0x0605EF4A, 0, ctx) };
            let b18 = read_u8(obj.wrapping_add(OBJ_OFF_BYTE_18));
            if b18 == 3 {
                unsafe { ext_08275060(obj.wrapping_add(OBJ_OFF_FIELD_0C), 0x0605EF4A, 0, b18) };
            }
            unsafe { ext_081fec5c(0, obj, 0, b18) };
        }
        // FFI calls: each is its own scoped block.
        unsafe { ext_0820c1fc(obj, 0, 0x34, ctx) };
        unsafe { ext_0820c1e6(obj.wrapping_add(OBJ_OFF_FIELD_0C), obj_in, 6, ctx) };
        let b36 = read_u8(obj.wrapping_add(OBJ_OFF_FLAG_36));
        let nb = b36 | 0x20;
        write_u8(obj.wrapping_add(OBJ_OFF_FLAG_36), nb as u8);
        arg2 = 6;
        arg3 = nb;
    }
    // FFI call in its own scoped block.
    let t = unsafe { ext_081fea68(obj_in, ctx, arg2, arg3) };
    if t == 0 {
        let b36 = read_u8(obj.wrapping_add(OBJ_OFF_FLAG_36));
        write_u8(obj.wrapping_add(OBJ_OFF_BYTE_18), 1);
        write_u8(obj.wrapping_add(OBJ_OFF_FLAG_36), (b36 & !0x20) as u8);
        return 0xD;
    }
    // FFI call in its own scoped block.
    unsafe { ext_081ff084(0, 0, arg2, arg3) };
    1
}
