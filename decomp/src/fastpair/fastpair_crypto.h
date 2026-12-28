/* fastpair_crypto.h - Fast Pair module crypto facade.
 *
 * The module carries NO crypto implementations: SHA-256 and
 * secp256r1 are the verified stock entries, AES is the stock
 * bt_os_layer driver (RESULTS-JZ gate 3). This facade only adds
 * the GFPS compositions over them (K = SHA-256(secret)[0..16),
 * HMAC-SHA256 and the Additional Data AES-CTR construction, both
 * mirroring the embedded SDK that the plan adopts as the
 * behavioural reference) plus the module's own memory helpers.
 */
#ifndef FASTPAIR_CRYPTO_H
#define FASTPAIR_CRYPTO_H

#include <stdint.h>
#include <stddef.h>

/* Module-local memory helpers (the freestanding build provides
 * its own, the MagicPairing precedent). */
void fp_memcpy(void *dst, const void *src, size_t n);
void fp_memset(void *dst, uint8_t val, size_t n);
int fp_memcmp(const void *a, const void *b, size_t n);
void fp_secure_zero(void *buf, size_t n);

/* SHA-256 over the stock entries. fp_sha256_init initialises the
 * context inline (no stock Init entry exists; gate 3). */
void fp_sha256_init(void *ctx);
int fp_sha256_update(void *ctx, const uint8_t *data, uint32_t len);
int fp_sha256_final(void *ctx, uint8_t out[32]);
int fp_sha256(const uint8_t *data, size_t len, uint8_t out[32]);

/* HMAC-SHA256 (Additional Data integrity, plan 1.2 extension). */
int fp_hmac_sha256(const uint8_t *key, size_t key_len,
                   const uint8_t *data, size_t data_len,
                   uint8_t out[32]);

/* AES-128 single-block over the stock driver entries. */
void fp_aes_ecb_encrypt(const uint8_t key[16], const uint8_t in[16],
                        uint8_t out[16]);
void fp_aes_ecb_decrypt(const uint8_t key[16], const uint8_t in[16],
                        uint8_t out[16]);

/* Additional Data AES-CTR (SDK construction): the buffer is
 * [8-byte nonce][payload]; the keystream block is AES(key, iv)
 * with iv = 8 zero bytes followed by the nonce, iv[0] incremented
 * per block, applied from offset 8. Encrypt and decrypt are the
 * same operation. */
void fp_aes_ctr_crypt(uint8_t *buf, size_t len, const uint8_t key[16]);

/* Random bytes from the stock generator. */
void fp_random(uint8_t *out, uint32_t len);

/* K = first 16 bytes of SHA-256(ECDH shared secret x-coordinate),
 * computed with the module's anti-spoofing private key against
 * the Seeker's ephemeral public key (64 bytes, X||Y big-endian).
 * Returns 0 on success. Fails when no identity is provisioned.
 * The stock shared_secret entry rejects a result point equal to
 * the peer point or its negation (gate 3); that propagates. */
int fp_create_session_key(const uint8_t seeker_pub[64],
                          uint8_t key_out[16]);

/* Generate an ephemeral key pair with the stock uECC (used by the
 * module's own test hooks; the provider flow itself is a
 * responder). Returns 0 on success. */
int fp_make_keypair(uint8_t pub_out[64], uint8_t priv_out[32]);

#endif /* FASTPAIR_CRYPTO_H */
