//! S865 stock function at 0x08244bec — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0824/indexed_byte_bit7_update__08244bec.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: full — a read-modify-write of one byte
//! of the indexed record n = ((a0 + 0x10) << 2) & 0xFF:
//! the byte is fetched into the 8-byte local block through
//! the first callee, its bit 7 is replaced with a1's low
//! bit, and the updated byte is written back through the
//! second callee, whose result is returned.

#![no_std]

extern "C" {
    fn ext_0824701c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08247060(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn indexed_byte_bit7_update__08244bec(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's 8-byte local block; only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut fbuf = core::mem::MaybeUninit::<[u32; 2]>::uninit();
    let bp = fbuf.as_mut_ptr() as *mut u8;
    // FFI calls and the block accesses: the unsafe
    // boundary. The block's zeroing is volatile and its
    // byte read/write plain, as in the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(8) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let n = ((a0.wrapping_add(0x10)) << 2) & 0xFF;
        let slot = (bp as u32).wrapping_add(4);
        ext_0824701c(n, slot, 1, 0);
        let b = core::ptr::read(bp.add(4) as *const u8) as u32;
        let nb = (b & !0x80) | ((a1 << 7) & 0x80);
        core::ptr::write(bp.add(4) as *mut u8, nb as u8);
        ext_08247060(n, slot, 1, nb)
    }
}
