#pragma once
#include "../Common/Platform.h"

class AesReference
{
public:
    static void Encrypt(const uint8_t* in, uint8_t* out, const uint8_t* key, size_t keyBytes);
    static void Decrypt(const uint8_t* in, uint8_t* out, const uint8_t* key, size_t keyBytes);

private:
    using State = uint8_t[4][4];
    using Words = uint8_t[60][4];

    static unsigned ExpandKey(const uint8_t* key, size_t keyBytes, Words& w);

    static void SubBytes(State& s);
    static void InvSubBytes(State& s);
    static void ShiftRows(State& s);
    static void InvShiftRows(State& s);
    static void MixColumns(State& s);
    static void InvMixColumns(State& s);

    static void AddRoundKey(State& s, const Words& w, unsigned round);
};