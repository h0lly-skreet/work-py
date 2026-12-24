#pragma once
#include "../Common/Platform.h"

class AesKeySchedule
{
public:
    static constexpr unsigned NB = 4;
    static constexpr unsigned MAX_ROUNDS = 14;
    static constexpr unsigned MAX_WORDS = NB * (MAX_ROUNDS + 1);

    static unsigned RoundsForKey(size_t keyBytes) { return static_cast<unsigned>(keyBytes / 4) + 6; }
    static unsigned Generate(const uint8_t* key, size_t keyBytes, uint32_t* encryptKeys, uint32_t* decryptKeys);

private:
    static uint32_t SubWord(uint32_t word);
    static uint32_t InvMixColumn(uint32_t column);
};