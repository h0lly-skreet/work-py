#include "AesKeySchedule.h"
#include "AesTables.h"
#include "GaloisField.h"
#include <cstring>

uint32_t AesKeySchedule::SubWord(uint32_t word)
{
    const auto& S = AesTables::SBox;
    return AesTables::MakeColumn(S[word & 0xFF], S[(word >> 8) & 0xFF], S[(word >> 16) & 0xFF], S[word >> 24]);
}

uint32_t AesKeySchedule::InvMixColumn(uint32_t column)
{
    const uint8_t s0 = static_cast<uint8_t>(column);
    const uint8_t s1 = static_cast<uint8_t>(column >> 8);
    const uint8_t s2 = static_cast<uint8_t>(column >> 16);
    const uint8_t s3 = static_cast<uint8_t>(column >> 24);

    auto mul = GaloisField::Multiply;
    const uint8_t r0 = mul(0x0E, s0) ^ mul(0x0B, s1) ^ mul(0x0D, s2) ^ mul(0x09, s3);
    const uint8_t r1 = mul(0x09, s0) ^ mul(0x0E, s1) ^ mul(0x0B, s2) ^ mul(0x0D, s3);
    const uint8_t r2 = mul(0x0D, s0) ^ mul(0x09, s1) ^ mul(0x0E, s2) ^ mul(0x0B, s3);
    const uint8_t r3 = mul(0x0B, s0) ^ mul(0x0D, s1) ^ mul(0x09, s2) ^ mul(0x0E, s3);

    return AesTables::MakeColumn(r0, r1, r2, r3);
}

unsigned Generate(const uint8_t* key, size_t keyBytes, uint32_t* encryptKeys, uint32_t* decryptKeys)
{
    const unsigned nk = static_cast<unsigned>(keyBytes / 4);
    const unsigned nr = nk + 6;
    const unsigned total = NB * (nr + 1);

    uint32_t* w = encryptKeys;
    std::memcpy(w, key, keyBytes);

    for (unsigned j = nk; j < total; ++j)
    {
        uint32_t wc = w[j - 1];
        if (j % nk == 0)
        {
            wc = RotateRight32(wc, 8);
            wc = SubWord(wc);
            wc ^= AesTables::Rcon[j / nk - 1];
        }
        else if (nk > 6 && j % nk == 4)
        {
            wc = SubWord(wc);
        }
        w[j] = w[j - nk] ^ wc;
    }

    for (unsigned round = 0; round <= nr; ++round)
        std::memcpy(decryptKeys + NB * round, encryptKeys + NB * (nr - round), NB * sizeof(uint32_t));
    
    for (unsigned i = NB; i < NB * nr; ++i)
        decryptKeys[i] = InvMixColumn(decryptKeys[i]);
    return nr; 
}