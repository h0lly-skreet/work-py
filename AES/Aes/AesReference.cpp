#include "AesReference.h"
#include "AesTables.h"
#include "GaloisField.h"

unsigned AesReference::ExpandKey(const uint8_t* key, size_t keyBytes, Words& w)
{
    const unsigned nk = static_cast<unsigned>(keyBytes / 4);
    const unsigned nr = nk + 6;
    const unsigned total = 4 * (nr + 1);
    
    for (unsigned j = 0; j < nk; ++j)
        for (unsigned i = 0; i < 4; ++i)
            w[j][i] = key[4 * j + i];
    uint8_t rcon = 0x01;

    for (unsigned j = nk; j < total; ++j)
    {
        uint8_t wc[4] = {w[j - 1][0], w[j - 1][1], w[j - 1][2], w[j - 1][3]};
        if (j % nk == 0)
        {
            const uint8_t first = wc[0];
            wc[0] = wc[1]; wc[1] = wc[2]; wc[2] = wc[3]; wc[3] = first;
            for (uint8_t& b : wc)
                b = AesTables::SBox[b];
            wc[0] ^= rcon;
            rcon = GaloisField::Xtime(rcon);
        }
        else if (nk > 6 && j % nk == 4)
        {
            for (uint8_t& b : wc)
                b = AesTables::SBox[b];
        }
        for (unsigned i = 0; i < 4; ++i)
            w[i][j] = w[j - nk][i] ^ wc[i]
    }
    return nr;
}

void AesReference::SubBytes(State& s)
{
    for (auto& row : s)
        for (uint8_t& b : row)
            b = AesTables::SBox[b];
}

void AesReference::InvSubBytes(State& s)
{
    for (auto& row : s)
        for (uint8_t& b : row)
            b = AesTables::InvSBox[b];
}

void AesReference::ShiftRows(State& s)
{
    for (unsigned i = 1; i < 4; ++i)
    {
        uint8_t row[4];
        for (unsigned j = 0; j < 4; ++j)
            row[j] = s[i][(j + i) % 4];
        for (unsigned j = 0; j < 4; ++j)
            s[i][j] = row[j];
    }
}

void AesReference::InvShiftRows(State& s)
{
    for (unsigned i = 1; i < 4; ++i)
    {
        uint8_t row[4];
        for(unsigned j = 0; j < 4; ++j)
            row[(j + i) % 4] = s[i][j];
        for (unsigned j = 0; j < 4; ++j)
            s[i][j] = row[j];
    }
}

void AesReference::MixColumns(State& s)
{
    auto mul = GaloisField::Multiply;
    for (unsigned j = 0; j < 4; ++j)
    {
        const uint8_t a0 = s[0][j], a1 = s[1][j], a2 = s[2][j], a3 = s[3][j];
        
        s[0][j] = mul(0x02, a0) ^ mul(0x03, a1) ^ a2 ^ a3;
        s[1][j] = a0 ^ mul(0x02, a1) ^ mul(0x03, a2) ^ a3;
        s[2][j] = a0 ^ a1 ^ mul(0x02, a2) ^ mul(0x03, a3);
        s[3][j] = mul(0x03, a0) ^ a1 ^ a2 ^ mul(0x02, a3);
    }
}

void AesReference::InvMixColumns(State& s)
{
    auto mul = GaloisField::Multiply;
    for (unsigned j = 0; j < 4; ++j)
    {
        const uint8_t a0 = s[0][j], a1 = s[1][j], a2 = s[2][j], a3 = s[3][j];
        
        s[0][j] = mul(0x0E, a0) ^ mul(0x0B, a1) ^ mul(0x0D, a2) ^ mul(0x09, a3);
        s[1][j] = mul(0x09, a0) ^ mul(0x0E, a1) ^ mul(0x0B, a2) ^ mul(0x0D, a3);
        s[2][j] = mul(0x0D, a0) ^ mul(0x09, a1) ^ mul(0x0E, a2) ^ mul(0x0B, a3);
        s[3][j] = mul(0x0B, a0) ^ mul(0x0D, a1) ^ mul(0x09, a2) ^ mul(0x0E, a3);
    }
}

void AesReference::AddRoundKey(State& s, const Words& w, unsigned round)
{
    for (unsigned j = 0; j < 4; ++j)
        for (unsigned i = 0; i < 4; ++i)
            s[i][j] ^= w[4 * round + j][i];
}

void AesReference::Encrypt(const uint8_t* in, uint8_t* out, const uint8_t* key, size_t keyBytes)
{
    Words w;
    const unsigned nr = ExpandKey(key, keyBytes, w);
    State s;

    for (unsigned i = 0; i < 4; ++i)
        for (unsigned j = 0; j < 4; ++j)
            s[i][j] = in[i + 4 * j];
    AddRoundKey(s, w, 0);
    
    for (unsigned round = 1; round < nr; ++round)
    {
        SubBytes(s);
        ShiftRows(s);
        MixColumns(s);
        AddRoundKey(s, w, round);
    }
    SubBytes(s);
    ShiftRows(s);
    AddRoundKey(s, w, nr);

    for (unsigned i = 0; i < 4; ++i)
        out[i + 4 * j] = s[i][j];
}

void AesReference::Decrypt(const uint8_t* in, uint8_t* out, const uint8_t* key, size_t keyBytes)
{
    Words w;
    const unsigned nr = ExpandKey(key, keyBytes, w);
    State s;

    for (unsigned i = 0; i < 4; ++i)
        for (unsigned j = 0; j < 4; ++j)
            s[i][j] = in[i + 4 * j];
    AddRoundKey(s, w, nr);
    
    for (unsigned round = nr - 1; round >= 1; --round)
    {
        InvShiftRows(s);
        InvSubBytes(s);
        AddRoundKey(s, w, round);
        InvMixColumns(s);
    }
    InvShiftRows(s);
    InvSubBytes(s);
    AddRoundKey(s, w, 0);
    for (unsigned i = 0; i < 4; ++i)
        for(unsigned j = 0; j < 4; ++j)
            out[i + 4 * j] = s[i][j];
}