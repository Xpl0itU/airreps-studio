//! S865 stock function at 0x08220810 — Rust port (Task IR2)
//! of the Task IJ readability rewrite in
//! `src/app/0822/app_fn_08220810.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped access
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).

#![no_std]

extern "C" {
    fn ext_0820c1e6(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821eb68(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821ec18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821ec48(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082207cc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309830(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e90(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The walked table base and its companion cell; the
/// walk advances the base by 12 per step.
const TABLE_BASE: u32 = 0x142347A0;
const TABLE_CELL: u32 = 0x1423479C;
const TABLE_STRIDE: u32 = 12;

/// Zero a raw buffer's first `len` bytes with the C's
/// volatile byte walk (one scoped block).
#[inline(always)]
fn zero_range(bp: *mut u8, len: usize) {
    unsafe {
        let mut zp = bp;
        while zp < bp.add(len) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
}

/// Plain (non-volatile) word write into the local
/// buffer at a byte offset, matching the C's plain buf
/// stores.
#[inline(always)]
fn buf_write_u32(bp: *mut u8, off: u32, value: u32) {
    unsafe { core::ptr::write(bp.add(off as usize) as *mut u32, value) }
}

/// Plain (non-volatile) halfword write into the local
/// buffer at a byte offset.
#[inline(always)]
fn buf_write_u16(bp: *mut u8, off: u32, value: u16) {
    unsafe { core::ptr::write(bp.add(off as usize) as *mut u16, value) }
}

/// Volatile byte read at a raw address (the walked
/// table bytes are raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile byte write at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn fn_08220810(fwd0: u32, fwd1: u32, fwd2: u32, tail: u32) -> u32 {
    // Mirroring the C's access mix (the buf stores are
    // plain in the C and plain here; its zeroing is
    // volatile in both). FFI calls: each is its own
    // scoped block.
    unsafe { ext_0821ec18(fwd0, fwd1, fwd2, tail) };
    unsafe { ext_08309260(0x08338C88, 0x06083EAE, 0, tail) };
    let saved = unsafe { ext_08309830(0x3E8, 0x06083EAE, 0, tail) };
    if saved == 0 {
        let v = unsafe { ext_08309260(0x08338C88, 0x06083EEC, 0, tail) };
        return unsafe { ext_0821ec48(v, 0x06083EEC, 0, tail) };
    }
    let mut buf = core::mem::MaybeUninit::<[u32; 10]>::uninit();
    let bp = buf.as_mut_ptr() as *mut u8;
    zero_range(bp, 40);
    let bufaddr = bp as u32;
    let mut base: u32 = TABLE_BASE;
    let mut i: u32 = 0;
    let mut x3: u32 = tail;
    loop {
        if i == 4 {
            // FFI calls: each is its own scoped block.
            unsafe { ext_082665c0(TABLE_CELL, 0, i, x3) };
            // MS2 merged store: the word zero at +28 and
            // the halfword 0x0101 over its low half are
            // the single word 0x0000_0101.
            buf_write_u32(bp, 28, 0x101);
            buf_write_u32(bp, 36, 0);
            buf_write_u32(bp, 32, 0x1864);
            let v = unsafe { ext_0821eb68(0xE, bufaddr.wrapping_add(28), TABLE_CELL, i) };
            let v = unsafe { ext_08309e90(saved, bufaddr.wrapping_add(28), TABLE_CELL, i) };
            return unsafe { ext_0821ec48(v, bufaddr.wrapping_add(28), TABLE_CELL, i) };
        }
        write_u8(base.wrapping_add(6), i as u8);
        let v = unsafe { ext_082207cc(base, saved, 0x3E8, x3) };
        if v != 0 {
            // FFI call in its own scoped block.
            unsafe { ext_08309260(0x08338C88, 0x06083F35, 1, i) };
        } else {
            // FFI call in its own scoped block.
            unsafe { ext_0820c1e6(base, saved, 6, x3) };
        }
        // Walking cursors (MS2, ME/MO form): the six
        // table bytes at base+5..base+0 scatter to the
        // buffer words at +20..+0, both descending.
        let mut sp = base.wrapping_add(5);
        let mut doff: u32 = 20;
        for _ in 0..6u32 {
            let byte = read_u8(sp);
            buf_write_u32(bp, doff, byte);
            sp = sp.wrapping_sub(1);
            doff = doff.wrapping_sub(4);
        }
        base = base.wrapping_add(TABLE_STRIDE);
        // FFI call in its own scoped block.
        unsafe { ext_08309260(0x08338C88, 0x06083F35 + 0x5D, 7, i) };
        x3 = i;
        i = i.wrapping_add(1);
    }
}
