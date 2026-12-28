//! S865 stock function at 0x0824b828 — Rust port (Task IR6)
//! of the Task IJ readability rewrite in
//! `src/app/0824/nvkey_f082_write_0x55__0824b828.c`
//! (entry under its Task IS name, the programme's
//! strongest: nvkey_f082_write_0x55). Written to the
//! Task IX idiom standard v2: the 16-byte buffer is a
//! `MaybeUninit` array zeroed by an explicit volatile
//! loop in one scoped block (a zeroed array literal is
//! chain-refused), then filled in safe code — every byte
//! is written before the address escapes — and each FFI
//! call sits in its own unsafe block. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: full — logs the first argument, lays
//! the three argument words into the buffer, overwrites
//! byte 7 (the top byte of the second word) with 0x55,
//! and writes that single byte as the value of NVKEY
//! 0xF082 through the callee (0xF082, buffer + 7, 1,
//! 0x55), returning its result. This is the F082
//! identity-reset trigger byte write.

#![no_std]

extern "C" {
    fn ext_081e640c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn nvkey_f082_write_0x55__0824b828(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    unsafe { ext_08309260(0x08339008, 0x060A65C7, 1, a0) };
    let mut storage = core::mem::MaybeUninit::<[u8; 16]>::uninit();
    let bp = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..16usize {
            core::ptr::write_volatile(bp.add(off), 0);
        }
    }
    let abuf: &mut [u8; 16] = unsafe { &mut *(bp as *mut [u8; 16]) };
    for (i, byte) in a0.to_le_bytes().iter().enumerate() {
        abuf[i] = *byte;
    }
    for (i, byte) in a1.to_le_bytes().iter().enumerate() {
        abuf[4 + i] = *byte;
    }
    for (i, byte) in a2.to_le_bytes().iter().enumerate() {
        abuf[8 + i] = *byte;
    }
    abuf[7] = 0x55;
    let abufaddr = abuf.as_ptr() as u32;
    unsafe { ext_081e640c(0xF082, abufaddr.wrapping_add(7), 1, 0x55) }
}
