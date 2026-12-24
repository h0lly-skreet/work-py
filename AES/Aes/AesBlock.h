#pragma once
#include "../Common/Platform.h"

struct AesBlock
{
    uint64_t half[2];
    
    friend FORCE_INLINE AesBlock operator^(const AesBlock& a, const AesBlock& b)
    {
        return { { a.half[0] ^ b.half[0], a.half[1] ^ b.half[1] } };
    }

    friend bool operator==(const AesBlock& a, const AesBlock& b)
    {
        return a.half[0] == b.half[0] && a.half[1] == b.half[1];
    }
};
