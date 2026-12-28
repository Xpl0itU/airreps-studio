//! S865 stock function at 0x081e05d8 — Rust port (Task IR)
//! of the Task IJ readability rewrite in
//! `src/app/081e/app_fn_081e05d8.c`, restated to the
//! Task IX idiom standard v2: the shipped port's single
//! function-wide unsafe block becomes scoped volatile
//! helpers with all control flow in safe code, the frame
//! zeroing is a range loop over the proven 1024 bytes,
//! and the tested flag bits are named constants.
//! Behaviour transcribed statement by statement from the
//! shipped port; proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IX /
//! adjudication-ix.json).

#![no_std]

extern "C" {
    fn ext_08249a84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0824b140(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825ee30(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const G: u32 = 0x1423AD10;
/// Bits 8 and 9 of the word at obj + 260 gate the body.
const GATE_BITS_8_9: u32 = 0x300;
/// Bit 1 of the two state words gates the two halves.
const GATE_BIT_1: u32 = 2;

#[inline(always)]
fn vread8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[inline(always)]
fn vread32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[no_mangle]
pub extern "C" fn fn_081e05d8(ctx: u32, msg: u32, obj: u32, _a3: u32) -> u32 {
    let pending = vread32(G + 0x78);
    if pending != 0 {
        return pending;
    }
    let ret = unsafe { ext_08309260(0x08338E10, 0x0601FFC4, 0, ctx) };
    if (vread32(obj + 260) & GATE_BITS_8_9) == 0 {
        return ret;
    }
    if (vread32(G + 0x7C) & GATE_BIT_1) != 0 {
        return ret;
    }
    let state = vread8(G + 0xB0);
    if state > 0xD {
        return ret;
    }
    // The C's scratch frame: 2048 bytes of stack, of which
    // the first 1024 are zeroed before use. Field offsets
    // below are the C's own.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let fp = frame.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(fp.add(off), 0);
        }
        ext_08309de0((fp as u32).wrapping_add(1000), msg, 8, 0);
    }
    let stage = unsafe { ext_08249a84(ctx, msg, state, obj) };
    if stage != 0 {
        return ret;
    }
    let fp_addr = fp as u32;
    unsafe {
        ext_08309de0(fp_addr.wrapping_add(1008), fp_addr.wrapping_add(1000), 8, 0);
    }
    let stage = unsafe {
        ext_0824b140(
            ctx,
            fp_addr.wrapping_add(992),
            fp_addr.wrapping_add(1008),
            fp_addr.wrapping_add(1016),
        )
    };
    if stage != 0 {
        return ret;
    }
    if (vread32(G + 0x80) & GATE_BIT_1) != 0 {
        return ret;
    }
    unsafe { ext_0825ee30(ctx, fp_addr.wrapping_add(992), obj, 0x08233AF3) }
}
