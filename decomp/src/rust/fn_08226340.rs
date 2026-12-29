//! S865 stock function at 0x08226340 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0822/app_fn_08226340.c` (gen_band render).
//! Idiom standard v2; proof via fw_opt_driver_rs.py
//! (see RESULTS-NC2A).
//!
//! Understanding: partial — it loads NVDM item
//! 0xE091 into a three-word stack struct (first
//! word initialised to 6, the load callee receiving
//! pointers to the first and second words), then
//! calls the audio-mode callee with mode 0x24, the
//! halfword at the struct's third word (zero
//! extended), the second word and 1, and finally
//! logs (module string 0x08338908, id 0x0608A63C,
//! level 3) with the load callee's result as the
//! fourth argument, returning the log result. The
//! render's later frame copies restate the loaded
//! values into dead frame slots and are not ported.

#![no_std]

// The layout is the render's frame struct: three
// consecutive words the load callee fills through
// the pointers passed to it.
#[repr(C)]
struct LoadBlock {
    word0: u32,
    word1: u32,
    word2: u32,
}

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_082357e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d9428(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08226340(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut block = LoadBlock { word0: 6, word1: 0, word2: 0 };
    let base = &mut block as *mut LoadBlock as *mut u32;
    // SAFETY: base points at the block's first word;
    // word1 sits one word later by the repr(C) layout.
    let word1_ptr = unsafe { base.add(1) };
    let loaded = unsafe { ext_082357e4(0xE091, word1_ptr as u32, base as u32, 6) };
    let half = (block.word2 & 0xFFFF) as u32;
    unsafe { ext_081d9428(0x24, half, block.word1, 1) };
    unsafe { ext_08309260(0x08338908, 0x0608A63C, 3, loaded) }
}
