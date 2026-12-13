#ifndef TARGETS_1562E_H
#define TARGETS_1562E_H

#include <stdint.h>
#include <stddef.h>

/* ============================================================================
 * Verified Airoha AB1562E & AB1563E Dual-Bud TWS Targets (SDK 0a7f931a)
 *   - TARGET_S62:  AirPods 4 V2 TB       (AB1563E, V31.6.62.15,   L+R)
 *   - TARGET_S65:  AirPods 4 V2 TB       (AB1562E, V31.6.65.6,    L+R)
 *   - TARGET_S45:  AirPods Gen 3 V1E TB  (AB1562E, V31.6.45.153,  L+R)
 *   - TARGET_S235: AirPods Gen 2 V3E TB  (AB1562E, V31.6.235.138, L+R)
 *
 * Boot-zeroed 16-byte SYSRAM anchor: 0x0420C750 (exact 16B cache-aligned gap
 * between cached SYSRAM .bss end 0x0420C750 and uncached SYSRAM 0x8420C760).
 * Windowed-ABI relay table: 0x080151C0 (inside 589B boot-stub zero padding).
 * ============================================================================ */

#define NVKEY_MAGIC_PAIRING         0xFC20u /* Verified 0 refs & absent in all 4 models */
#define MP_CID                      0x0030u /* Apple MagicPairing L2CAP Fixed Channel */
#define MP_MSG_MORE_DATA            0x0601u /* Airoha Stream MESSAGE_MORE_DATA */
#define MP_AWS_SYNC_TAG             0x5Au   /* Dual-bud AWS-MCE Partner sync tag */

#define MP_ANCHOR_DRAM_ADDR         0x0420C750u

/* Shared AB1562E / AB1563E Mask ROM L2CAP & BLE symbols (verified identical on all 4 models) */
#define ADDR_ROM_BLE_SET_ADV_EN     0x04309EF8u /* (void *handler, uint8_t enable) */
#define ADDR_ROM_L2CAP_GET_SRC_H    0x0430B9A4u /* (uint16_t cid, uint32_t *out_id) -> void* */
#define ADDR_ROM_L2CAP_GET_SNK_H    0x0430BA80u /* (uint16_t cid, uint32_t *out_id) -> void* */
#define ADDR_ROM_L2CAP_GET_LOC_CID  0x0430BE24u /* (uint16_t handle, uint16_t cid) -> uint16_t */
#define ADDR_ROM_L2CAP_GET_REM_CID  0x0430BE64u /* (uint16_t cid) -> uint16_t */
#define ADDR_ROM_L2CAP_GET_CH_MTU   0x0430BF74u /* (uint16_t cid) -> uint16_t */

#ifndef MP_HOST_TEST

#if defined(TARGET_S62)
/* ---- S62: AirPods 4 V2 TB (AB1563E, V31.6.62.15) ---- */
#define LOCAL_BDADDR_RAM_ADDR       0x04504190u
#define BLE_ADV_HANDLER_ADDR        0x28120778u
#define L2CAP_DYN_SRC_TBL_ADDR      0x04503B4Cu
#define L2CAP_DYN_SINK_TBL_ADDR     0x04504AC0u
#define L2CAP_DYN_REMCID_TBL_ADDR   0x04503C34u
#define L2CAP_DYN_MTU_TBL_ADDR      0x04503C38u

#define ADDR_HW_TRNG_BYTES          0x280E7614u
#define ADDR_NVKEY_READ_FULL        0x280F15E4u
#define ADDR_NVKEY_WRITE_FULL       0x280F144Cu
#define ADDR_FW_MALLOC              0x04595774u
#define ADDR_FW_FREE                0x04595700u
#define ADDR_NEWTON_SEND_AACP       0x28030344u
#define ADDR_SINK_CLAIM             0x280C3EC8u
#define ADDR_SINK_MAP               0x28116FD0u
#define ADDR_SINK_FLUSH             0x28116FE8u
#define ADDR_ORIG_L2CAP_SINK_FLUSH  0x280C3CF8u
#define ADDR_ORIG_L2CAP_RX_DELIVER  0x280C41BCu
#define ADDR_SOURCE_SIZE            0x28116F38u
#define ADDR_SOURCE_MAP             0x28116F50u
#define ADDR_SOURCE_DROP            0x28116F68u
#define ADDR_STREAM_SINK_FROM_SRC   0x280C4C44u
#define ADDR_ACL_IDX_FROM_HANDLE    0x28092F84u
#define ADDR_REMOTE_BDADDR_BY_IDX   0x280930A0u
#define ADDR_HCI_SEND_CMD           0x2809DBC0u
#define ADDR_BLE_ENCRYPT_REQ        0x280A6A14u
#define ADDR_ORIG_LINKKEY_LOOKUP    0x28098850u
#define ADDR_AWS_SYNC_SEND          0x280D857Cu
#define ADDR_ORIG_AWS_NAME_RX       0x280D3E48u

#elif defined(TARGET_S65)
/* ---- S65: AirPods 4 V2 TB (AB1562E, V31.6.65.6) ---- */
#define LOCAL_BDADDR_RAM_ADDR       0x04504080u
#define BLE_ADV_HANDLER_ADDR        0x28125A68u
#define L2CAP_DYN_SRC_TBL_ADDR      0x04503A3Cu
#define L2CAP_DYN_SINK_TBL_ADDR     0x045049B0u
#define L2CAP_DYN_REMCID_TBL_ADDR   0x04503B24u
#define L2CAP_DYN_MTU_TBL_ADDR      0x04503B28u

#define ADDR_HW_TRNG_BYTES          0x280E95CCu
#define ADDR_NVKEY_READ_FULL        0x280F3594u
#define ADDR_NVKEY_WRITE_FULL       0x280F33FCu
#define ADDR_FW_MALLOC              0x04595774u
#define ADDR_FW_FREE                0x04595700u
#define ADDR_NEWTON_SEND_AACP       0x280321BCu
#define ADDR_SINK_CLAIM             0x280C5EF8u
#define ADDR_SINK_MAP               0x2811C1B0u
#define ADDR_SINK_FLUSH             0x2811C1C8u
#define ADDR_ORIG_L2CAP_SINK_FLUSH  0x280C5D28u
#define ADDR_ORIG_L2CAP_RX_DELIVER  0x280C61ECu
#define ADDR_SOURCE_SIZE            0x2811C118u
#define ADDR_SOURCE_MAP             0x2811C130u
#define ADDR_SOURCE_DROP            0x2811C148u
#define ADDR_STREAM_SINK_FROM_SRC   0x280C6C74u
#define ADDR_ACL_IDX_FROM_HANDLE    0x2809515Cu
#define ADDR_REMOTE_BDADDR_BY_IDX   0x28095278u
#define ADDR_HCI_SEND_CMD           0x2809FD98u
#define ADDR_BLE_ENCRYPT_REQ        0x280A8BECu
#define ADDR_ORIG_LINKKEY_LOOKUP    0x2809AA28u
#define ADDR_AWS_SYNC_SEND          0x280DA5ACu
#define ADDR_ORIG_AWS_NAME_RX       0x280D5E78u

#elif defined(TARGET_S45)
/* ---- S45: AirPods Gen 3 V1E TB (AB1562E, V31.6.45.153) ---- */
#define LOCAL_BDADDR_RAM_ADDR       0x04504200u
#define BLE_ADV_HANDLER_ADDR        0x28125A98u
#define L2CAP_DYN_SRC_TBL_ADDR      0x04503BBCu
#define L2CAP_DYN_SINK_TBL_ADDR     0x04504B30u
#define L2CAP_DYN_REMCID_TBL_ADDR   0x04503CA4u
#define L2CAP_DYN_MTU_TBL_ADDR      0x04503CA8u

#define ADDR_HW_TRNG_BYTES          0x280E9D64u
#define ADDR_NVKEY_READ_FULL        0x280F3A4Cu
#define ADDR_NVKEY_WRITE_FULL       0x280F38B4u
#define ADDR_FW_MALLOC              0x0459577Cu
#define ADDR_FW_FREE                0x04595708u
#define ADDR_NEWTON_SEND_AACP       0x280333ECu
#define ADDR_SINK_CLAIM             0x280C6630u
#define ADDR_SINK_MAP               0x2811C148u
#define ADDR_SINK_FLUSH             0x2811C160u
#define ADDR_ORIG_L2CAP_SINK_FLUSH  0x280C6460u
#define ADDR_ORIG_L2CAP_RX_DELIVER  0x280C6924u
#define ADDR_SOURCE_SIZE            0x2811C0B0u
#define ADDR_SOURCE_MAP             0x2811C0C8u
#define ADDR_SOURCE_DROP            0x2811C0E0u
#define ADDR_STREAM_SINK_FROM_SRC   0x280C73ACu
#define ADDR_ACL_IDX_FROM_HANDLE    0x280954DCu
#define ADDR_REMOTE_BDADDR_BY_IDX   0x280955F8u
#define ADDR_HCI_SEND_CMD           0x280A0118u
#define ADDR_BLE_ENCRYPT_REQ        0x280A8F6Cu
#define ADDR_ORIG_LINKKEY_LOOKUP    0x2809ADA8u
#define ADDR_AWS_SYNC_SEND          0x280DAD44u
#define ADDR_ORIG_AWS_NAME_RX       0x280D6610u

#elif defined(TARGET_S235)
/* ---- S235: Classic AirPods Gen 2 V3E TB (AB1562E, V31.6.235.138) ---- */
#define LOCAL_BDADDR_RAM_ADDR       0x04504190u
#define BLE_ADV_HANDLER_ADDR        0x2811F118u
#define L2CAP_DYN_SRC_TBL_ADDR      0x04503B4Cu
#define L2CAP_DYN_SINK_TBL_ADDR     0x04504AC0u
#define L2CAP_DYN_REMCID_TBL_ADDR   0x04503C34u
#define L2CAP_DYN_MTU_TBL_ADDR      0x04503C38u

#define ADDR_HW_TRNG_BYTES          0x280E605Cu
#define ADDR_NVKEY_READ_FULL        0x280EFD44u
#define ADDR_NVKEY_WRITE_FULL       0x280EFBACu
#define ADDR_FW_MALLOC              0x0459577Cu
#define ADDR_FW_FREE                0x04595708u
#define ADDR_NEWTON_SEND_AACP       0x280301E4u
#define ADDR_SINK_CLAIM             0x280C2A48u
#define ADDR_SINK_MAP               0x28115A88u
#define ADDR_SINK_FLUSH             0x28115AA0u
#define ADDR_ORIG_L2CAP_SINK_FLUSH  0x280C2878u
#define ADDR_ORIG_L2CAP_RX_DELIVER  0x280C2D3Cu
#define ADDR_SOURCE_SIZE            0x281159F0u
#define ADDR_SOURCE_MAP             0x28115A08u
#define ADDR_SOURCE_DROP            0x28115A20u
#define ADDR_STREAM_SINK_FROM_SRC   0x280C37C4u
#define ADDR_ACL_IDX_FROM_HANDLE    0x28091964u
#define ADDR_REMOTE_BDADDR_BY_IDX   0x28091A80u
#define ADDR_HCI_SEND_CMD           0x2809C5A0u
#define ADDR_BLE_ENCRYPT_REQ        0x280A53F4u
#define ADDR_ORIG_LINKKEY_LOOKUP    0x28097230u
#define ADDR_AWS_SYNC_SEND          0x280D7154u
#define ADDR_ORIG_AWS_NAME_RX       0x280D2A20u

#else
#error "Define TARGET_S62, TARGET_S65, TARGET_S45, TARGET_S235, or MP_HOST_TEST"
#endif

#define FN_XT(ret, addr, ...) ((ret (*)(__VA_ARGS__))((uintptr_t)(addr)))

#define fw_trng_bytes           FN_XT(void,            ADDR_HW_TRNG_BYTES,         uint8_t *, uint32_t)
#define fw_nvkey_read           FN_XT(uint16_t,        ADDR_NVKEY_READ_FULL,       uint16_t, void *, uint16_t)
#define fw_nvkey_write          FN_XT(int32_t,         ADDR_NVKEY_WRITE_FULL,      uint16_t, const void *, uint16_t)
#define fw_malloc               FN_XT(void *,          ADDR_FW_MALLOC,             uint32_t)
#define fw_free                 FN_XT(void,            ADDR_FW_FREE,               void *)
#define fw_newton_send_aacp     FN_XT(void,            ADDR_NEWTON_SEND_AACP,      void *, uint16_t, const uint8_t *)
#define fw_sink_claim           FN_XT(uint32_t,        ADDR_SINK_CLAIM,            void *, uint32_t)
#define fw_sink_map             FN_XT(uint8_t *,       ADDR_SINK_MAP,              void *)
#define fw_sink_flush           FN_XT(int32_t,         ADDR_SINK_FLUSH,            void *, uint32_t)
#define fw_orig_l2cap_flush     FN_XT(int32_t,         ADDR_ORIG_L2CAP_SINK_FLUSH, void *, uint32_t)
#define fw_orig_l2cap_rx_deliv  FN_XT(void,            ADDR_ORIG_L2CAP_RX_DELIVER, void *, void *)
#define fw_source_size          FN_XT(uint16_t,        ADDR_SOURCE_SIZE,           void *)
#define fw_source_map           FN_XT(const uint8_t *, ADDR_SOURCE_MAP,            void *)
#define fw_source_drop          FN_XT(void,            ADDR_SOURCE_DROP,           void *, uint16_t)
#define fw_sink_from_src        FN_XT(void *,          ADDR_STREAM_SINK_FROM_SRC,  void *)
#define fw_acl_idx              FN_XT(uint8_t,         ADDR_ACL_IDX_FROM_HANDLE,   uint16_t)
#define fw_remote_bdaddr        FN_XT(const uint8_t *, ADDR_REMOTE_BDADDR_BY_IDX,  uint8_t)
#define fw_hci_send_cmd         FN_XT(void,            ADDR_HCI_SEND_CMD,          uint8_t, uint16_t, uint8_t, const void *)
#define fw_ble_set_adv_en       FN_XT(void,            ADDR_ROM_BLE_SET_ADV_EN,    void *, uint8_t)
#define fw_ble_encrypt_req      FN_XT(uint8_t,         ADDR_BLE_ENCRYPT_REQ,       void *, const uint8_t *, const uint8_t *, uint32_t)
#define fw_orig_lk_lookup       FN_XT(uint16_t,        ADDR_ORIG_LINKKEY_LOOKUP,   uint32_t, uint32_t, void *)
#define fw_aws_sync_send        FN_XT(void,            ADDR_AWS_SYNC_SEND,         uint16_t, const uint8_t *)
#define fw_orig_aws_name_rx     FN_XT(void,            ADDR_ORIG_AWS_NAME_RX,      const uint8_t *, uint16_t)

#define fw_rom_l2cap_src_h      FN_XT(void *,          ADDR_ROM_L2CAP_GET_SRC_H,   uint16_t, uint32_t *)
#define fw_rom_l2cap_snk_h      FN_XT(void *,          ADDR_ROM_L2CAP_GET_SNK_H,   uint16_t, uint32_t *)
#define fw_rom_l2cap_loc_cid    FN_XT(uint16_t,        ADDR_ROM_L2CAP_GET_LOC_CID, uint16_t, uint16_t)
#define fw_rom_l2cap_rem_cid    FN_XT(uint16_t,        ADDR_ROM_L2CAP_GET_REM_CID, uint16_t)
#define fw_rom_l2cap_ch_mtu     FN_XT(uint16_t,        ADDR_ROM_L2CAP_GET_CH_MTU,  uint16_t)

static inline const uint8_t *fw_local_bdaddr(void) {
    return (const uint8_t *)(uintptr_t)LOCAL_BDADDR_RAM_ADDR;
}
static inline uint16_t fw_source_acl_handle(const void *src) {
    return *(const uint16_t *)((const uint8_t *)src + 54u);
}

#else /* MP_HOST_TEST: mock platform hooks implemented in test_1562e_host.c */

void           host_trng_bytes(uint8_t *dst, uint32_t len);
uint16_t       host_nvkey_read(uint16_t id, void *buf, uint16_t len);
int32_t        host_nvkey_write(uint16_t id, const void *buf, uint16_t len);
void          *host_malloc(uint32_t size);
void           host_free(void *ptr);
void           host_newton_send_aacp(void *conn_ctx, uint16_t len, const uint8_t *buf);
uint32_t       host_sink_claim(void *sink, uint32_t extra);
uint8_t       *host_sink_map(void *sink);
int32_t        host_sink_flush(void *sink, uint32_t amount);
int32_t        host_orig_l2cap_flush(void *sink, uint32_t amount);
void           host_orig_l2cap_rx_deliv(void *src, void *pkt_buf);
uint16_t       host_source_size(void *src);
const uint8_t *host_source_map(void *src);
void           host_source_drop(void *src, uint16_t amount);
void          *host_sink_from_src(void *src);
uint8_t        host_acl_idx(uint16_t handle);
const uint8_t *host_remote_bdaddr(uint8_t idx);
void           host_hci_send_cmd(uint8_t src, uint16_t opcode, uint8_t len, const void *p);
void           host_ble_set_adv_en(void *handler, uint8_t enable);
uint8_t        host_ble_encrypt_req(void *cb, const uint8_t *key_le, const uint8_t *pt_le, uint32_t arg3);
uint16_t       host_orig_lk_lookup(uint32_t addr_lo, uint32_t addr_hi, void *rec);
void           host_aws_sync_send(uint16_t len, const uint8_t *buf);
void           host_orig_aws_name_rx(const uint8_t *buf, uint16_t len);
void          *host_rom_l2cap_src_h(uint16_t cid, uint32_t *out_id);
void          *host_rom_l2cap_snk_h(uint16_t cid, uint32_t *out_id);
uint16_t       host_rom_l2cap_loc_cid(uint16_t handle, uint16_t cid);
uint16_t       host_rom_l2cap_rem_cid(uint16_t cid);
uint16_t       host_rom_l2cap_ch_mtu(uint16_t cid);
const uint8_t *host_local_bdaddr(void);
uint16_t       host_source_acl_handle(const void *src);
void          *host_anchor_ptr(void);

#define fw_trng_bytes           host_trng_bytes
#define fw_nvkey_read           host_nvkey_read
#define fw_nvkey_write          host_nvkey_write
#define fw_malloc               host_malloc
#define fw_free                 host_free
#define fw_newton_send_aacp     host_newton_send_aacp
#define fw_sink_claim           host_sink_claim
#define fw_sink_map             host_sink_map
#define fw_sink_flush           host_sink_flush
#define fw_orig_l2cap_flush     host_orig_l2cap_flush
#define fw_orig_l2cap_rx_deliv  host_orig_l2cap_rx_deliv
#define fw_source_size          host_source_size
#define fw_source_map           host_source_map
#define fw_source_drop          host_source_drop
#define fw_sink_from_src        host_sink_from_src
#define fw_acl_idx              host_acl_idx
#define fw_remote_bdaddr        host_remote_bdaddr
#define fw_hci_send_cmd         host_hci_send_cmd
#define fw_ble_set_adv_en       host_ble_set_adv_en
#define fw_ble_encrypt_req      host_ble_encrypt_req
#define fw_orig_lk_lookup       host_orig_lk_lookup
#define fw_aws_sync_send        host_aws_sync_send
#define fw_orig_aws_name_rx     host_orig_aws_name_rx
#define fw_rom_l2cap_src_h      host_rom_l2cap_src_h
#define fw_rom_l2cap_snk_h      host_rom_l2cap_snk_h
#define fw_rom_l2cap_loc_cid    host_rom_l2cap_loc_cid
#define fw_rom_l2cap_rem_cid    host_rom_l2cap_rem_cid
#define fw_rom_l2cap_ch_mtu     host_rom_l2cap_ch_mtu
#define fw_local_bdaddr         host_local_bdaddr
#define fw_source_acl_handle    host_source_acl_handle

#define BLE_ADV_HANDLER_ADDR    0x28125A98u

#endif /* MP_HOST_TEST */

/* Exported crypto & hook symbols */
void     mp_aes128_ecb(const uint8_t key[16], const uint8_t in[16], uint8_t out[16]);
void     mp_aes_siv_encrypt(const uint8_t siv_key[32], const uint8_t *pt, size_t pt_len, uint8_t *out_siv_ct);
int      mp_aes_siv_decrypt(const uint8_t siv_key[32], const uint8_t *siv_ct, size_t siv_ct_len, uint8_t *out_pt);
void     mp_kdf1_ratchet(uint8_t key[16], uint32_t steps);
void     mp_kdf2_siv_key(const uint8_t acc_key[16], uint8_t siv_key[32]);
void     mp_kdf3_link_key(const uint8_t local_rand2[16], const uint8_t remote_rand[16], uint8_t link_key[16]);
void     mp_derive_ble_rpa(const uint8_t irk_le[16], const uint8_t rand3[3], uint8_t rpa_le[6]);

int32_t  mp_l2cap_sink_flush_hook(void *sink, uint32_t amount);
void     mp_l2cap_rx_deliver_hook(void *source, void *pkt_buf);
void    *mp_l2cap_get_src_handler(uint16_t cid, uint32_t *out_id);
void    *mp_l2cap_get_sink_handler(uint16_t cid, uint32_t *out_id);
uint16_t mp_l2cap_get_remote_cid(uint16_t cid);
uint16_t mp_l2cap_get_channel_mtu(uint16_t cid);
uint16_t mp_l2cap_get_local_cid(uint16_t handle, uint16_t cid);
uint32_t mp_cid30_handler(void *task, uint16_t msg_id, void *msg, uint32_t id_ext);
void     mp_aacp_send_0031_hook(void *conn_ctx, uint16_t orig_len, const uint8_t *orig_buf);
uint32_t mp_aacp_rx_hook(void *conn_ctx, const uint8_t *pkt, uint16_t len);
uint16_t mp_link_key_lookup_hook(uint32_t addr_lo, uint32_t addr_hi, void *rec);
uint8_t  mp_ble_adv_encrypt_hook(void *cb, const uint8_t *orig_key_le, const uint8_t *pt_le, uint32_t arg3);
void     mp_aws_rx_hook(const uint8_t *buf, uint16_t len);
void     mp_init_hook(void);

#endif /* TARGETS_1562E_H */
