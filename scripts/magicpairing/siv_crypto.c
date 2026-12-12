#include "airoha_targets.h"

void mp_memcpy(void *dst, const void *src, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (size_t i = 0; i < n; i++) d[i] = s[i];
}

void mp_memset(void *dst, uint8_t val, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    for (size_t i = 0; i < n; i++) d[i] = val;
}

int mp_memcmp(const void *a, const void *b, size_t n) {
    const uint8_t *pa = (const uint8_t *)a;
    const uint8_t *pb = (const uint8_t *)b;
    uint8_t diff = 0;
    for (size_t i = 0; i < n; i++) diff |= (uint8_t)(pa[i] ^ pb[i]);
    return (int)diff;
}

int mp_is_all_zero(const uint8_t *buf, size_t n) {
    uint8_t acc = 0;
    for (size_t i = 0; i < n; i++) acc |= buf[i];
    return acc == 0;
}

/* Single-block AES-128-ECB backed by Airoha hardware AES driver (0x081FC5BC).
 * Note: bt_os_layer_aes_encrypt requires out.length == 32 (non-cacheable DMA block). */
void mp_aes128_ecb(const uint8_t key[16], const uint8_t in[16], uint8_t out[16]) {
    uint8_t out_buf[32];
    uint8_t in_buf[16];
    uint8_t key_buf[16];
    mp_memset(out_buf, 0, sizeof(out_buf));
    mp_memcpy(in_buf, in, 16);
    mp_memcpy(key_buf, key, 16);

    bt_os_layer_aes_buffer_t b_out = { out_buf, 32 };
    bt_os_layer_aes_buffer_t b_in  = { in_buf,  16 };
    bt_os_layer_aes_buffer_t b_key = { key_buf, 16 };
    fw_aes_encrypt(&b_out, &b_in, &b_key);
    mp_memcpy(out, out_buf, 16);
}

static void xor16(uint8_t out[16], const uint8_t a[16], const uint8_t b[16]) {
    for (int i = 0; i < 16; i++) out[i] = (uint8_t)(a[i] ^ b[i]);
}

/* RFC 5297 Section 2.3: dbl(S) in GF(2^128), poly x^128 + x^7 + x^2 + x + 1. */
static void gf128_dbl(const uint8_t in[16], uint8_t out[16]) {
    /* Carry from the sign bit, written in shift form: this is the form the
     * shipped v1.5.0 binary was compiled from (verified during the build
     * reconstruction, see docs/icloud-connect-analysis.md F1) — the ternary
     * form is semantically identical but compiles to different code. */
    uint8_t carry = (uint8_t)(((int32_t)(int8_t)in[0] >> 31) & 0x87);
    for (int i = 0; i < 15; i++) {
        out[i] = (uint8_t)((in[i] << 1) | (in[i + 1] >> 7));
    }
    out[15] = (uint8_t)((in[15] << 1) ^ carry);
}

/* RFC 4493 AES-128-CMAC (handles any length including 0, 16, 38, 64). */
static void aes128_cmac(const uint8_t key[16], const uint8_t *msg, size_t len, uint8_t mac[16]) {
    uint8_t zero[16];
    uint8_t L[16], K1[16], K2[16];
    mp_memset(zero, 0, 16);
    mp_aes128_ecb(key, zero, L);
    gf128_dbl(L, K1);
    gf128_dbl(K1, K2);

    size_t n = (len + 15u) / 16u;
    int complete;
    if (n == 0) {
        n = 1;
        complete = 0;
    } else {
        complete = ((len % 16u) == 0);
    }

    uint8_t last_block[16];
    const uint8_t *tail = msg + (n - 1u) * 16u;
    if (complete) {
        xor16(last_block, tail, K1);
    } else {
        size_t rem = len - (n - 1u) * 16u;
        uint8_t padded[16];
        mp_memset(padded, 0, 16);
        if (rem > 0) mp_memcpy(padded, tail, rem);
        padded[rem] = 0x80u;
        xor16(last_block, padded, K2);
    }

    uint8_t X[16], Y[16];
    mp_memset(X, 0, 16);
    for (size_t i = 0; i + 1u < n; i++) {
        xor16(Y, X, msg + i * 16u);
        mp_aes128_ecb(key, Y, X);
    }
    xor16(Y, X, last_block);
    mp_aes128_ecb(key, Y, mac);
}

/* F5 fix (fork): S2V for plaintext longer than the staging buffer in
 * s2v_no_ad. Computes exactly the RFC 5297 result — T = pt with the final
 * 16 bytes XORed with D, then AES-CMAC over T — by streaming the CBC-MAC
 * chain, so no large stack buffer is needed. Previously a plaintext
 * > 80 bytes fell through s2v_no_ad entirely and left the SIV output
 * uninitialised (unreachable with today's 38/64-byte callers, but a
 * latent bug one caller change away from firing). */
static void s2v_no_ad_large(const uint8_t k1[16], const uint8_t *pt, size_t pt_len, uint8_t v[16]) {
    uint8_t zero[16], D[16], L[16], K1[16], K2[16];
    mp_memset(zero, 0, 16);
    aes128_cmac(k1, zero, 16, D);
    mp_aes128_ecb(k1, zero, L);
    gf128_dbl(L, K1);
    gf128_dbl(K1, K2);

    size_t n = (pt_len + 15u) / 16u; /* number of CMAC blocks, >= 6 here */
    int complete = ((pt_len % 16u) == 0);
    uint8_t X[16], Y[16], last_block[16];
    mp_memset(X, 0, 16);

    /* Chain every block before the D-XOR window verbatim. The window is
     * the final 16 plaintext bytes: exactly the last block when the
     * length is a multiple of 16, otherwise it straddles the last two
     * blocks (offset `rem` into the penultimate block). */
    size_t verbatim = complete ? (n - 1u) : (n - 2u);
    for (size_t i = 0; i < verbatim; i++) {
        xor16(Y, X, pt + i * 16u);
        mp_aes128_ecb(k1, Y, X);
    }
    if (complete) {
        for (int i = 0; i < 16; i++) {
            last_block[i] = (uint8_t)(pt[(n - 1u) * 16u + (size_t)i] ^ D[i]);
        }
        xor16(last_block, last_block, K1);
    } else {
        size_t rem = pt_len - (n - 1u) * 16u; /* 1..15 */
        uint8_t blk[16], padded[16];
        mp_memcpy(blk, pt + (n - 2u) * 16u, 16);
        for (size_t i = rem; i < 16u; i++) blk[i] ^= D[i - rem];
        xor16(Y, X, blk);
        mp_aes128_ecb(k1, Y, X);
        mp_memset(padded, 0, 16);
        mp_memcpy(padded, pt + (n - 1u) * 16u, rem);
        for (size_t i = 0; i < rem; i++) padded[i] ^= D[16u - rem + i];
        padded[rem] = 0x80u;
        xor16(last_block, padded, K2);
    }
    xor16(Y, X, last_block);
    mp_aes128_ecb(k1, Y, v);
}

/* RFC 5297 Section 2.4 S2V(K1, [plaintext]) with ZERO AD components!
 * Verified against macOS bluetoothd ccsiv_one_shot(adata=NULL, adata_len=0). */
static void s2v_no_ad(const uint8_t k1[16], const uint8_t *pt, size_t pt_len, uint8_t v[16]) {
    uint8_t zero[16], D[16];
    mp_memset(zero, 0, 16);
    aes128_cmac(k1, zero, 16, D);

    /* Max MagicPairing plaintext is 64 bytes (38B Acc->Host, 64B Host->Acc). */
    uint8_t T[80];
    if (pt_len > sizeof(T)) {
        s2v_no_ad_large(k1, pt, pt_len, v);
    } else if (pt_len >= 16u) {
        mp_memcpy(T, pt, pt_len);
        for (int i = 0; i < 16; i++) {
            T[pt_len - 16u + (size_t)i] ^= D[i];
        }
        aes128_cmac(k1, T, pt_len, v);
    } else if (pt_len < 16u) {
        uint8_t dbl_D[16], padded[16];
        gf128_dbl(D, dbl_D);
        mp_memset(padded, 0, 16);
        if (pt_len > 0) mp_memcpy(padded, pt, pt_len);
        padded[pt_len] = 0x80u;
        xor16(T, dbl_D, padded);
        aes128_cmac(k1, T, 16, v);
    }
}

/* RFC 5297 Section 2.6 AES-CTR with Q = V & (1^64 || 0 || 1^31 || 0 || 1^31). */
static void aes_ctr_siv(const uint8_t k2[16], const uint8_t siv[16],
                        const uint8_t *in, size_t len, uint8_t *out) {
    uint8_t ctr[16];
    mp_memcpy(ctr, siv, 16);
    ctr[8]  &= 0x7Fu;
    ctr[12] &= 0x7Fu;

    uint32_t low = ((uint32_t)ctr[12] << 24) | ((uint32_t)ctr[13] << 16) |
                   ((uint32_t)ctr[14] << 8)  | ((uint32_t)ctr[15]);

    uint8_t ks[16];
    for (size_t off = 0; off < len; off += 16u) {
        ctr[12] = (uint8_t)(low >> 24);
        ctr[13] = (uint8_t)(low >> 16);
        ctr[14] = (uint8_t)(low >> 8);
        ctr[15] = (uint8_t)(low);
        mp_aes128_ecb(k2, ctr, ks);
        size_t chunk = (len - off < 16u) ? (len - off) : 16u;
        for (size_t i = 0; i < chunk; i++) {
            out[off + i] = (uint8_t)(in[off + i] ^ ks[i]);
        }
        low += 1u;
    }
}

void mp_aes_siv_encrypt(const uint8_t siv_key[32], const uint8_t *pt, size_t pt_len, uint8_t *out_siv_ct) {
    s2v_no_ad(siv_key, pt, pt_len, out_siv_ct);
    aes_ctr_siv(siv_key + 16, out_siv_ct, pt, pt_len, out_siv_ct + 16);
}

int mp_aes_siv_decrypt(const uint8_t siv_key[32], const uint8_t *siv_ct, size_t siv_ct_len, uint8_t *out_pt) {
    if (siv_ct_len < 16u) return -1;
    size_t pt_len = siv_ct_len - 16u;
    uint8_t expected_v[16];
    aes_ctr_siv(siv_key + 16, siv_ct, siv_ct + 16, pt_len, out_pt);
    s2v_no_ad(siv_key, out_pt, pt_len, expected_v);
    if (mp_memcmp(expected_v, siv_ct, 16) != 0) {
        mp_memset(out_pt, 0, pt_len);
        return -1;
    }
    return 0;
}

/* KDF1: Key Ratcheting — acc_key = AES-128-ECB(acc_key, 0^16) repeated `steps` times. */
void mp_kdf1_ratchet(uint8_t key[16], uint32_t steps) {
    uint8_t zero[16], next[16];
    mp_memset(zero, 0, 16);
    for (uint32_t i = 0; i < steps; i++) {
        mp_aes128_ecb(key, zero, next);
        mp_memcpy(key, next, 16);
    }
}

/* KDF2: SIV_Key = AES(acc_key, "bt_aessivauthent") || AES(acc_key, "bt_aessivencrypt"). */
void mp_kdf2_siv_key(const uint8_t acc_key[16], uint8_t siv_key[32]) {
    static const uint8_t k_auth[16] = {
        'b','t','_','a','e','s','s','i','v','a','u','t','h','e','n','t'
    };
    static const uint8_t k_enc[16] = {
        'b','t','_','a','e','s','s','i','v','e','n','c','r','y','p','t'
    };
    mp_aes128_ecb(acc_key, k_auth, siv_key);
    mp_aes128_ecb(acc_key, k_enc,  siv_key + 16);
}

/* KDF3: LinkKey = AES(local_rand2, remote_rand) XOR AES(remote_rand, 0^16). */
void mp_kdf3_link_key(const uint8_t local_rand2[16], const uint8_t remote_rand[16], uint8_t link_key[16]) {
    uint8_t zero[16], t1[16], t2[16];
    mp_memset(zero, 0, 16);
    mp_aes128_ecb(local_rand2, remote_rand, t1);
    mp_aes128_ecb(remote_rand, zero, t2);
    xor16(link_key, t1, t2);
}

/* BLE RPA ah(MagicAccIRK, prand) verified against macOS LE_AH (0x10018290D):
 * - irk_le is in BLE/HCI LSB-first order (as sent in AACP 0x0031 TLV 0x0001).
 * - LE_AH reverses irk_le -> irk_be before AES-128-ECB(irk_be, 0^13 || prand_be).
 * - Output rpa_le is in BLE air / HCI LSB-first order:
 *     { hash_be[2], hash_be[1], hash_be[0], prand_be[2], prand_be[1], prand_be[0] }. */
void mp_derive_ble_rpa(const uint8_t irk_le[16], const uint8_t rand3[3], uint8_t rpa_le[6]) {
    uint8_t irk_be[16], pt[16], e[16];
    for (int i = 0; i < 16; i++) irk_be[i] = irk_le[15 - i];
    mp_memset(pt, 0, 16);
    pt[13] = (uint8_t)((rand3[0] & 0x3Fu) | 0x40u); /* RPA top bits = 01 */
    pt[14] = rand3[1];
    pt[15] = rand3[2];
    mp_aes128_ecb(irk_be, pt, e);
    rpa_le[0] = e[15];
    rpa_le[1] = e[14];
    rpa_le[2] = e[13];
    rpa_le[3] = pt[15];
    rpa_le[4] = pt[14];
    rpa_le[5] = pt[13];
}
