// GS item-1 micro-bench: seeded-window generation throughput.
#[path = "../src/mt.rs"]
mod mt;
use std::time::Instant;

fn main() {
    let n: u32 = std::env::args()
        .nth(1)
        .and_then(|s| s.parse().ok())
        .unwrap_or(100);
    let _ = mt::seeded_window(0x0400_0000, 0x80_0000, 999);
    let t = Instant::now();
    let mut acc: u64 = 0;
    for c in 0..n {
        let a = mt::seeded_window(0x0400_0000, 0x80_0000, c);
        let b = mt::seeded_window(0x1400_0000, 0x40_0000, c);
        acc = acc.wrapping_add(a[12345] as u64 + b[54321] as u64);
    }
    let dt = t.elapsed().as_secs_f64();
    println!(
        "seeded_window 12MB x{n}: {:.1} ms/set (acc {acc})",
        dt * 1000.0 / n as f64
    );
}
