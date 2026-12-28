//! S865 stock function at 0x08244bec — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0824/indexed_byte_bit7_update__08244bec.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV3 (the function-owned
//! block becomes a safe byte array once zeroed; FFI
//! calls scoped).
//!
//! Understanding: full — a read-modify-write of one byte
//! of the indexed record n = ((a0 + 0x10) << 2) & 0xFF:
//! the byte is fetched into the 8-byte local block through
//! the first callee, its bit 7 is replaced with the second
//! argument's low bit, and the updated byte is written
//! back through the second callee, whose result is
//! returned.

#![no_std]

extern "C" {
    fn ext_0824701c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08247060(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The updated byte lives at block + 4.
const BYTE_OFF_4: usize = 4;

#[no_mangle]
pub extern "C" fn indexed_byte_bit7_update__08244bec(
    index_bits: u32,
    new_bit7: u32,
    _a2: u32,
    _a3: u32,
) -> u32 {
    // The C's 8-byte local block.
    let mut fbuf = core::mem::MaybeUninit::<[u8; 8]>::uninit();
    let bp = fbuf.as_mut_ptr() as *mut u8;
    // Volatile zeroing of the block: one scoped block
    // for the compound raw operation (the chain-honest
    // initialisation; see the v2 standard §2).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(8) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let n = ((index_bits.wrapping_add(0x10)) << 2) & 0xFF;
    let slot = (bp as u32).wrapping_add(BYTE_OFF_4 as u32);
    unsafe { ext_0824701c(n, slot, 1, 0) };
    // The block is function-owned and fully zeroed
    // above, and the fetch callee has filled the byte:
    // the read-modify-write is plain safe code over the
    // byte view (v2 §5, owned-memory rule). The view
    // ends before the write-back call.
    let nb = {
        let block = unsafe { fbuf.assume_init_mut() };
        let b = block[BYTE_OFF_4] as u32;
        let nb = (b & !0x80) | ((new_bit7 << 7) & 0x80);
        block[BYTE_OFF_4] = nb as u8;
        nb
    };
    unsafe { ext_08247060(n, slot, 1, nb) }
}
