//! S865 stock function at 0x081f4838 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/081f/init_record_ffff_fields__081f4838.c` (renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: full (mechanics).
//!
//! Name evidence: the state cell at 0x142312B0 holds the
//! block pointer; when it is zero the body installs the
//! default block at 0x142312A4, clears the block's first
//! 12 bytes through the clear callee, and sets its three
//! halfword fields at +6/+8/+10 to 0xFFFF.

#![no_std]

extern "C" {
    fn ext_081ebdfc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Address of the cell holding the current block pointer.
const CELL: u32 = 0x142312B0;
/// Block installed when the cell is still zero.
const DEFAULT_BLOCK: u32 = 0x142312A4;

#[no_mangle]
pub extern "C" fn init_record_ffff_fields__081f4838(_a0: u32, _a1: u32, _a2: u32, ctx: u32) -> u32 {
    // FFI calls and volatile accesses to the cell and
    // the block it names: the unsafe boundary. The cell
    // is re-read after the clear call, exactly as in
    // the C, because the callee may have replaced it.
    unsafe {
        ext_08309260(0x083393DC, 0x0602491C, 0, ctx);
        let mut block = core::ptr::read_volatile(CELL as *const u32);
        if block == 0 {
            core::ptr::write_volatile(CELL as *mut u32, DEFAULT_BLOCK);
            block = DEFAULT_BLOCK;
        }
        ext_082665c0(block, 0, 0xC, block);
        let block_word = core::ptr::read_volatile(CELL as *const u32);
        let block = block_word as *mut u8;
        core::ptr::write_volatile(block.add(6) as *mut u16, 0xFFFF);
        core::ptr::write_volatile(block.add(8) as *mut u16, 0xFFFF);
        core::ptr::write_volatile(block.add(10) as *mut u16, 0xFFFF);
        // OC Phase 1 (NX R1 F11): stock tail-branches to
        // the registration function 0x081ebdfc with
        // (0xD, 0x081F48A9, 0xFFFF, block).
        ext_081ebdfc(0x0D, 0x081F48A9, 0xFFFF, block_word)
    }
}
