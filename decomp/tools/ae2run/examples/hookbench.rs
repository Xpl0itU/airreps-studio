// Item-3 hook-cost micro-bench (Task GQ): a hot Thumb loop
// (~200k instructions per run) under four hook shapes:
//   none     — no code hook, count=0
//   count    — no code hook, count=40000-style cap passed
//   empty    — per-instruction CODE hook that does nothing
//   span     — CODE hook with run_vma's shape (span check +
//              early return, sentinel check)
// Usage: hookbench <variant> <runs>
use std::time::Instant;
use unicorn_engine::unicorn_const::{Arch, HookType, Mode, Prot};
use unicorn_engine::{RegisterARM, Unicorn};

const ADDR: u64 = 0x1000;
const SENT: u64 = 0x9000;

fn main() {
    let args: Vec<String> = std::env::args().collect();
    let variant = args.get(1).map(|s| s.as_str()).unwrap_or("none");
    let runs: u32 = args.get(2).and_then(|s| s.parse().ok()).unwrap_or(30);
    // loop: movs r0,#200 (0x20C8); 1: subs r0,#1 (0x3801);
    // bne 1b (0xD1FD); bx lr (0x4770) -- ~600 instructions
    let code: &[u8] = &[0xC8, 0x20, 0x01, 0x38, 0xFD, 0xD1, 0x70, 0x47];
    let mut uc = Unicorn::new(Arch::ARM, Mode::THUMB | Mode::MCLASS).unwrap();
    uc.mem_map(ADDR, 0x1000, Prot::ALL).unwrap();
    uc.mem_map(SENT, 0x1000, Prot::ALL).unwrap();
    uc.mem_write(ADDR, code).unwrap();
    uc.mem_write(SENT, &[0x70, 0x47]).unwrap();
    match variant {
        "empty" => {
            uc.add_code_hook(1, 0, |_uc, _a, _s| {}).unwrap();
        }
        "span" => {
            uc.add_code_hook(1, 0, move |uc, address, _s| {
                let a = address as u32;
                if (ADDR as u32) <= a && a < (ADDR as u32) + 8 {
                    return;
                }
                if SENT as u32 <= a && a < SENT as u32 + 0x1000 {
                    return;
                }
                let lr = uc.reg_read(RegisterARM::LR).unwrap_or(0) as u32;
                uc.reg_write(RegisterARM::PC, lr as u64).ok();
            })
            .unwrap();
        }
        _ => {}
    }
    let count = if variant == "count" { 40000 } else { 0 };
    // warmup
    for _ in 0..3 {
        uc.reg_write(RegisterARM::LR, SENT | 1).unwrap();
        uc.emu_start(ADDR | 1, SENT, 0, count).unwrap();
    }
    let t = Instant::now();
    for _ in 0..runs {
        uc.reg_write(RegisterARM::LR, SENT | 1).unwrap();
        uc.emu_start(ADDR | 1, SENT, 0, count).unwrap();
    }
    let el = t.elapsed().as_secs_f64();
    println!(
        "{variant}: {:.1} us/run over {runs} runs ({:.2} ns/insn at ~600 insn/run)",
        el / runs as f64 * 1e6,
        el / runs as f64 * 1e9 / 600.0
    );
    let _ = HookType::CODE;
}
