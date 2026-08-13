#pragma once
#include <cstdint>
#include <cstddef>

class AES256 {
public:
    AES256(const uint8_t key[32]);
    void decrypt_block(const uint8_t in[16], uint8_t out[16]);
    void decrypt_cbc(const uint8_t* iv, const uint8_t* ciphertext, size_t len, uint8_t* plaintext);

private:
    uint8_t round_keys[240];
    void key_expansion(const uint8_t key[32]);
    void inv_cipher(const uint8_t in[16], uint8_t out[16]);
    void inv_sub_bytes(uint8_t state[16]);
    void inv_shift_rows(uint8_t state[16]);
    void inv_mix_columns(uint8_t state[16]);
    void add_round_key(uint8_t state[16], const uint8_t* round_key);

    static const uint8_t SBOX[256];
    static const uint8_t INV_SBOX[256];
    static const uint8_t RCON[11];

    static uint8_t gmul(uint8_t a, uint8_t b);
};

void sha256(const uint8_t* data, size_t len, uint8_t out[32]);
