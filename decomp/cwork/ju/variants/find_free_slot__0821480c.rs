//! S865 stock function at 0x0821480c — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/0821/app_fn_0821480c.c`, restated to the
//! Task IX idiom standard v2: the three open-coded flag
//! probes become one loop over the proven offset set,
//! carrying the last probed byte to the miss path exactly
//! as the C does. Behaviour transcribed statement by
//! statement from the shipped port; proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IX /
//! adjudication-ix.json).

#![no_std]

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const TABLE_BASE: u32 = 0x142330B8;
const SLOT_STRIDE: u32 = 0x14;
// The three flag bytes sit one slot stride apart from
// +16 (Task JU: computed arithmetically — a materialised
// offset table landed in .rodata, which the package
// path refuses).

#[inline(always)]
fn read_flag(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[no_mangle]
pub extern "C" fn find_free_slot__0821480c(a0: u32, a1: u32, ctx: u32, _a3: u32) -> u32 {
    let mut last_flag = 0;
    for index in 0..3u32 {
        let flag = read_flag(TABLE_BASE + 16 + SLOT_STRIDE * index);
        if flag == 0 {
            return TABLE_BASE.wrapping_add(SLOT_STRIDE * index as u32);
        }
        last_flag = flag;
    }
    unsafe {
        ext_08309260(0x08337F68, 0x0609EFCB, a1, a0 | (ctx << 8) | (last_flag << 16));
    }
    0
}
