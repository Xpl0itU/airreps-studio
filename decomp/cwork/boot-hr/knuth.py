"""Limb-level simulation of 0x080068e0 paths A' and C digit steps,
transcribed from the disassembly (see RESULTS-HR). Verifies the
analytic subtract-2 constructions before they go to the probe."""
M = 0xFFFFFFFF

def digit(qhat_num, v_top, v_low, v, u2):
    """One Knuth digit step as the code performs it.
    Returns (q, T_final, hit_sub1, hit_sub2)."""
    q = qhat_num // v_top
    rhat = qhat_num - v_top * q
    T = ((rhat << 16) | u2) & M
    P = (q * v_low) & M
    sub1 = sub2 = False
    if P > T:
        T = (T + v) & M
        carry = (T < v)  # adds r3,r7,r3 carry-out == (T_old + v) >= 2^32
        sub1 = True
        if carry:
            q -= 1
            return q, T, sub1, sub2
        if P <= T:
            q -= 1
            return q, T, sub1, sub2
        q -= 2
        T = (T + v) & M
        sub2 = True
    return q, (T - P) & M, sub1, sub2

def path_aprime(N_hi, N_lo, d):
    """Path A' (single-word divisor, clz(d) != 0, d <= N_hi).
    Returns (hit_blocks, q_words)."""
    s = 32 - d.bit_length()
    assert s != 0 and d <= N_hi and d != 0
    v = (d << s) & M
    v_top, v_low = v >> 16, v & 0xFFFF
    hits = set()
    num = N_hi >> (32 - s)
    U_hi = (((N_hi << s) & M) | (N_lo >> (32 - s))) & M
    u2 = U_hi >> 16
    q1, rem1, s1, s2 = digit(num, v_top, v_low, v, u2)
    if s1: hits.add(0x8006A68)
    if s2: hits.update((0x8006A72, 0x8006A78))
    # digit 2: numerator = rem1 (T-P after digit 1), low limb = u1
    u1 = U_hi & 0xFFFF
    q2, rem2, t1, t2 = digit(rem1, v_top, v_low, v, u1)
    if t1: hits.add(0x8006A94)
    if t2: hits.update((0x8006A9C, 0x8006AA0))
    return hits

def path_c(N_hi, N_lo, D_hi, D_lo):
    """Path C digit 1 (two-word divisor, clz(D_hi) != 0, D_hi <= N_hi)."""
    s = 32 - D_hi.bit_length()
    assert s != 0 and D_hi <= N_hi and D_hi != 0
    ip = 32 - s
    V_hi = (((D_hi << s) & M) | (D_lo >> ip)) & M
    v_top, v_low = V_hi >> 16, V_hi & 0xFFFF
    num = N_hi >> ip
    U_mid = (((N_hi << s) & M) | (N_lo >> ip)) & M
    u2 = U_mid >> 16
    q1, rem1, s1, s2 = digit(num, v_top, v_low, V_hi, u2)
    hits = set()
    if s1: hits.add(0x8006AEE)
    if s2: hits.update((0x8006AF6, 0x8006AFA))
    return hits

# Construction 1: path A' digit-1 subtract-2 (stage-A chain)
h = path_aprime(0xFFFE0000, 0, 1)
print("A' N=FFFE0000:0 d=1 hits:", [hex(x) for x in sorted(h)])
# Construction 2: path C digit-1 subtract-2 (stage-C arm)
h = path_c(0xFFFE0000, 0, 1, 0x0001FFFE)
print("C  N=FFFE0000:0 D=1:0001FFFE hits:", [hex(x) for x in sorted(h)])

# Search: path A' digit-2 subtract-2 (stage-B arm 0x8006aa0).
import random
rng = random.Random(42)
found = None
for it in range(400000):
    s = rng.choice((31, 30, 29, 28))
    v_top = rng.randrange(0x8000, 0x10000)
    v_low = rng.randrange(0xF000, 0x10000)
    v = (v_top << 16) | v_low
    if v >> s == 0 or (v >> s).bit_length() != 32 - s:
        continue
    d = v >> s
    num = rng.randrange(0, 1 << s)
    q = num // v_top
    rhat = num - q * v_top
    u2 = rng.randrange(0, 0x10000)
    q1, rem1, s1, s2 = digit(num, v_top, v_low, v, u2)
    if rem1 < (1 << 30):
        continue
    u1 = rng.randrange(0, 0x10000)
    q2, rem2, t1, t2 = digit(rem1, v_top, v_low, v, u1)
    if t2:
        # map back: N_hi = (num << (32-s)) | m ; U_hi = (m << s) | t
        # choose U_hi with limbs (u2, u1): U_hi = (u2 << 16) | u1
        U_hi = (u2 << 16) | u1
        m = U_hi >> s
        N_hi = ((num << (32 - s)) | m) & M
        t = U_hi & ((1 << s) - 1)
        N_lo = (t << (32 - s)) & M
        if d > N_hi or d == 0:
            continue
        hh = path_aprime(N_hi, N_lo, d)
        if 0x8006AA0 in hh:
            found = (N_hi, N_lo, d, s)
            print(f"A' digit2 sub2 found after {it}: N={N_hi:#010x}:{N_lo:#010x} "
                  f"d={d:#x} s={s} hits:", [hex(x) for x in sorted(hh)])
            break
if not found:
    print("A' digit2 sub2: not found in search budget")
