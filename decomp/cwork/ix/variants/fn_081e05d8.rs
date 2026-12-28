//! S865 stock function at 0x081e05d8 — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/081e/app_fn_081e05d8.c`, restated to the
//! Task IX idiom standard v2: the shipped port's single
//! function-wide unsafe block becomes scoped volatile
//! helpers with all control flow in safe code, the frame
//! zeroing is a range loop, and the tested flag bits are
//! named constants. (An earlier v2 draft of this record
//! was written against the wrong function body and the
//! gate discarded it 0/79 — see RESULTS-IX §5; this
//! restatement is transcribed from the shipped port
//! itself.) Behaviour transcribed statement by statement
//! from the shipped port; proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IX /
//! adjudication-ix.json).

#![no_std]

extern "C" {
    fn ext_081df5e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081df604(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081df6e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e18ac(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const G: u32 = 0x1420A904;
/// Bits 8 and 9 of the word at obj + 260 gate the body.
const GATE_BITS_8_9: u32 = 0x300;
/// Bit 1 of the state words gates each stage.
const GATE_BIT_1: u32 = 2;

#[inline(always)]
fn vread32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[inline(always)]
fn vwrite32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_081e05d8(default_ret: u32, obj: u32, a2: u32, _a3: u32) -> u32 {
    // The C's _frame[2048] stack area ([u32; 512] here,
    // 4-aligned by construction), first 1024 bytes zeroed;
    // every access below is through the helpers or an FFI
    // call, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let fp = frame.as_mut_ptr() as *mut u8;
    let fp_addr = fp as u32;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(fp.add(off), 0);
        }
    }
    vwrite32(fp_addr + 992, a2);
    if obj == 0 {
        return default_ret;
    }
    if a2 == 0 {
        return default_ret;
    }
    if vread32(obj + 4) != 0 {
        return default_ret;
    }
    if (vread32(obj + 260) & GATE_BITS_8_9) == 0 {
        return default_ret;
    }
    vwrite32(fp_addr + 984, 4);
    vwrite32(fp_addr + 988, 0x16);
    // The (a_next, b_next, c_next) triple is the argument
    // set for the next ext_081df5e0 call; each stage below
    // rewrites it, as the C does.
    let w272 = vread32(G + 272);
    let mut a_next: u32 = 0x16;
    let mut b_next: u32 = a2;
    let mut c_next: u32 = w272;
    if (w272 & GATE_BIT_1) == 0 {
        unsafe {
            ext_081df6e0(1, 0x11, a2, w272);
            ext_08309260(0x08339318, 0x06012F1A, 1, 0x11);
        }
        a_next = 0x06012F1A;
        b_next = 1;
        c_next = 0x11;
    }
    let w336 = vread32(G + 336);
    c_next = w336;
    if (w336 & GATE_BIT_1) == 0 {
        let t = unsafe { ext_081df5e0(0x15, a_next, w336 << 30, w336) };
        if t == 0 {
            unsafe {
                ext_08309260(0x08339318, 0x06012F55, t, w336);
                ext_081e18ac(3, 1, t, w336);
            }
        }
        unsafe {
            ext_081df604(1, 0x15, a2, w336);
        }
        a_next = 0x15;
        b_next = a2;
        c_next = w336;
    }
    let mut ret = default_ret;
    let e0 = vread32(fp_addr + 984);
    if e0 != 0x16 {
        let t = unsafe { ext_081df5e0(e0, a_next, b_next, c_next) };
        ret = t;
        if t != 0 {
            let w2 = vread32(G.wrapping_add(e0 << 4));
            if (w2 & GATE_BIT_1) == 0 {
                unsafe {
                    ext_081df6e0(1, e0, a2, w2);
                }
                ret = unsafe { ext_08309260(0x08339318, 0x06012F8A, 1, e0) };
            }
        }
    }
    let w32 = vread32(G + 32);
    let w0 = vread32(G);
    let m = (w32 | w0) & GATE_BIT_1;
    if m != 0 {
        return ret;
    }
    unsafe {
        ext_081df604(1, 2, a2, w0);
        ext_081df604(1, m, a2, w0);
        ext_08309260(0x08339318, 0x06012FCD, m, w0)
    }
}
