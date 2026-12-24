// Item-4 copy-cost probe (Task GQ): FFI mem_write/mem_read
// of the 12 MB window set vs plain host memcpy of the same
// bytes, and the snapshot-style read+compare.
use std::time::Instant;
use unicorn_engine::unicorn_const::{Arch, Mode, Prot};
use unicorn_engine::Unicorn;

fn main() {
    let reps = 30;
    let mut uc = Unicorn::new(Arch::ARM, Mode::THUMB | Mode::MCLASS).unwrap();
    uc.mem_map(0x0400_0000, 0x80_0000, Prot::ALL).unwrap();
    uc.mem_map(0x1400_0000, 0x40_0000, Prot::ALL).unwrap();
    let a = vec![0x5Au8; 0x80_0000];
    let b = vec![0xA5u8; 0x40_0000];
    let t = Instant::now();
    for _ in 0..reps {
        uc.mem_write(0x0400_0000, &a).unwrap();
        uc.mem_write(0x1400_0000, &b).unwrap();
    }
    let wr = t.elapsed().as_secs_f64() / reps as f64;
    let t = Instant::now();
    let mut sink = 0u8;
    for _ in 0..reps {
        let v = uc.mem_read_as_vec(0x0400_0000, 0x80_0000).unwrap();
        sink ^= v[12345];
        let w = uc.mem_read_as_vec(0x1400_0000, 0x40_0000).unwrap();
        sink ^= w[12345];
    }
    let rd = t.elapsed().as_secs_f64() / reps as f64;
    let mut dst = vec![0u8; 0x80_0000];
    let t = Instant::now();
    for _ in 0..reps {
        dst.copy_from_slice(&a);
        sink ^= dst[12345];
    }
    let mc = t.elapsed().as_secs_f64() / reps as f64;
    println!("mem_write 12MB: {:.2} ms | mem_read 12MB: {:.2} ms | memcpy 8MB: {:.2} ms (sink {sink})",
             wr * 1e3, rd * 1e3, mc * 1e3);
}
