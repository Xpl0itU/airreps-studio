//! S865 stock function at 0x081f3aa4 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/081f/app_fn_081f3aa4.c`, restated to the
//! Task IX idiom standard v2: the shipped port's single
//! function-wide unsafe block becomes scoped volatile
//! helpers, and the duplicated if/else write script
//! (whose arms differed only in the written values)
//! becomes value selection followed by one write
//! sequence. The halfword accesses at obj+odd offsets
//! are unaligned-capable in the original and stay
//! read/write_unaligned (same memory effect; the harness
//! observes memory, not access granularity). Behaviour
//! transcribed statement by statement from the shipped
//! port; proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IX /
//! adjudication-ix.json).

#![no_std]

extern "C" {
    fn ext_081dd604(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ee06a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f424a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f4288(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309850(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a0c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const G: u32 = 0x14206FE4;

#[inline(always)]
fn vread8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[inline(always)]
fn vread16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

#[inline(always)]
fn vread32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[inline(always)]
fn vwrite8(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value as u8) }
}

#[inline(always)]
fn vwrite32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[inline(always)]
fn write_unaligned_half(addr: u32, value: u16) {
    unsafe { core::ptr::write_unaligned(addr as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_081f3aa4(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's _frame[2048] stack area ([u32; 512] here),
    // first 1024 bytes zeroed with the C's volatile loop.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let fp = frame.as_mut_ptr() as *mut u8;
    let fp_addr = fp as u32;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(fp.add(off), 0);
        }
    }
    let v0 = vread8(G + 6) >> 4;
    let b5 = vread8(G + 5);
    vwrite32(fp_addr + 960, b5);
    let hw = vread16(G + 12);
    let obj = unsafe { ext_081f424a(v0, 0x5D, hw, 0x41) };
    if obj == 0 {
        return 0;
    }
    let mut out = obj.wrapping_add(0x15);
    let mut prev2: u32 = 0;
    let mut prev3: u32 = 0x41;
    let mut b4 = vread8(G + 4);
    for i in 0..4u32 {
        let bit = (b4 >> i) & 1;
        let off = i << 1;
        let base2 = obj.wrapping_add(off);
        // The C's two arms write the same nine fields;
        // the set bit selects frame values, the clear bit
        // selects zeros.
        let (h5, h13, b_out, h25, h33, h41, h49, b36, b40);
        if bit != 0 {
            unsafe {
                ext_081dd604(i, fp_addr + 972, bit, prev3);
            }
            h5 = vread16(fp_addr + 974) as u16;
            h13 = vread16(fp_addr + 976) as u16;
            b_out = vread8(fp_addr + 982);
            h25 = vread16(fp_addr + 984) as u16;
            h33 = vread16(fp_addr + 978) as u16;
            h41 = vread16(fp_addr + 986) as u16;
            h49 = vread16(fp_addr + 988) as u16;
            b36 = vread8(fp_addr + 990);
            b40 = vread8(fp_addr + 972);
        } else {
            h5 = 0;
            h13 = 0;
            b_out = 0;
            h25 = 0;
            h33 = 0;
            h41 = 0;
            h49 = 0;
            b36 = 0;
            b40 = 0;
        }
        write_unaligned_half(base2 + 5, h5);
        write_unaligned_half(base2 + 13, h13);
        vwrite8(out, b_out);
        write_unaligned_half(base2 + 25, h25);
        write_unaligned_half(base2 + 33, h33);
        write_unaligned_half(base2 + 41, h41);
        write_unaligned_half(base2 + 49, h49);
        vwrite8(out + 36, b36);
        vwrite8(out + 40, b40);
        prev2 = bit;
        prev3 = base2;
        out = out.wrapping_add(1);
        b4 = vread8(G + 4);
    }
    vwrite8(obj, 0);
    unsafe {
        ext_0830a0c0(0, fp_addr + 968, prev2, prev3);
    }
    let fw = vread32(fp_addr + 968);
    unsafe {
        core::ptr::write_unaligned((obj + 1) as *mut u32, fw);
    }
    let b5b = vread8(G + 5);
    let mut ret = unsafe { ext_081ee06a(obj, b5b, 0, fw) };
    if ret != 0 {
        ret = unsafe { ext_081f4288(obj, b5b, 0, fw) };
    }
    let b20 = vread8(G + 20);
    if b20 != 0 {
        return ret;
    }
    let w = vread32(G);
    if w == 0 {
        return ret;
    }
    vwrite32(fp_addr + 960, 0);
    unsafe {
        ext_08309850(w, 3, 0, 0);
    }
    let w2 = vread32(G);
    vwrite32(fp_addr + 960, 0);
    ret = unsafe { ext_08309850(w2, 5, 0, 0) };
    vwrite32(G, 0);
    ret
}
