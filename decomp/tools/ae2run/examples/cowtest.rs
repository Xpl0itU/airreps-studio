// Micro-reproduction for the GQ item-2 pooled-cover segfault:
// CoW context save/restore cycles over ae2run's exact region
// layout, with per-cycle host fill writes + a guest snippet
// that writes RAM and returns. No hooks with state, no chain.
use unicorn_engine::unicorn_const::{Arch, Mode, Prot};
use unicorn_engine::{RegisterARM, Unicorn};

const PAGE: u64 = 0x1000;
const IMG: (u64, u64) = (0x0800_0000, 0x100_0000);
const RAM: [(u64, u64); 3] = [(0x0000_0000, 0x4000), (0x0400_0000, 0x80_0000), (0x1400_0000, 0x40_0000)];
const STACK: u64 = 0x2000_0000;
const SCRATCH: u64 = 0x2001_0000;
const SENTINEL: u64 = 0x2002_0000;

fn main() {
    let iters: u32 = std::env::args().nth(1).and_then(|s| s.parse().ok()).unwrap_or(40);
    let mut uc = Unicorn::new(Arch::ARM, Mode::THUMB | Mode::MCLASS).unwrap();
    uc.ctl_set_context_mode(unicorn_engine::unicorn_const::ContextMode::MEMORY).unwrap();
    uc.mem_map(IMG.0, IMG.1, Prot::ALL).unwrap();
    uc.mem_map(RAM[1].0, RAM[1].1, Prot::ALL).unwrap();
    uc.mem_map(RAM[2].0, RAM[2].1, Prot::ALL).unwrap();
    uc.mem_map(STACK, 0x10000, Prot::ALL).unwrap();
    uc.mem_map(SCRATCH, 0x10000, Prot::ALL).unwrap();
    uc.mem_map(RAM[0].0, RAM[0].1, Prot::ALL).unwrap();
    uc.mem_map(SENTINEL, PAGE, Prot::ALL).unwrap();
    // image bytes (zeros are fine) + sentinel stub (bx lr)
    uc.mem_write(SENTINEL, &[0x70, 0x47]).unwrap();
    // guest snippet at 0x08010000: str r0,[r1]; str r0,[r2]; bx lr
    let code: &[u8] = &[0x08, 0x60, 0x10, 0x60, 0x70, 0x47];
    let addr = 0x0801_0000u64;
    uc.mem_write(addr, code).unwrap();
    let mut base = uc.context_alloc().unwrap();
    uc.context_save(&mut base).unwrap();
    let fill = vec![0xA5u8; 0x80_0000];
    for i in 0..iters {
        uc.context_restore(&base).unwrap();
        // host fill writes, like a case's seeded windows
        uc.mem_write(RAM[1].0, &fill).unwrap();
        uc.mem_write(RAM[2].0, &fill[..0x40_0000]).unwrap();
        uc.mem_write(addr, code).unwrap();
        uc.ctl_remove_cache(addr, addr + code.len() as u64).unwrap();
        uc.reg_write(RegisterARM::R0, 0xdead_beef).unwrap();
        uc.reg_write(RegisterARM::R1, RAM[1].0 + 0x100).unwrap();
        uc.reg_write(RegisterARM::R2, RAM[2].0 + 0x200).unwrap();
        uc.reg_write(RegisterARM::SP, STACK + 0x8000).unwrap();
        uc.reg_write(RegisterARM::LR, SENTINEL | 1).unwrap();
        let r = uc.emu_start(addr | 1, SENTINEL, 0, 40000);
        println!("iter {i}: emu={r:?} pc={:#x}", uc.reg_read(RegisterARM::PC).unwrap_or(0));
    }
    println!("SURVIVED {iters} cycles");
}
