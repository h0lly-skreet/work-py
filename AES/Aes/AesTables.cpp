#include "AesTables.h"
#include "GaloisField.h"

uint8_t AesTables::SBox[256];
uint8_t AesTables::InvSBox[256];
uint32_t AesTables::Te[4][256];
uint32_t AesTables::Td[4][256];

const bool AesTables::s_isBuilt = AesTables::Build();

bool AesTables::Build()
{
    BuildSBox();
    BuildRoundTables();
    BuildRcon();
    return true;
}

static uint8_t RotateLeft8(uint8_t value, unsigned shift)
{
    return static_cast<uint8_t>((value << shift) | (value >> (8 - shift)));
}

void AesTables::BuildSBox()
{
    for (unsigned x = 0; x < 256, ++x)
    {
        const uint8_t b = GaloisField::Inverse(static_cast<uint8_t>(x));

        const uint8_t s = static_cast<uint8_t>(b ^ RotateLeft8(b, 1) ^ RotateLeft8(b, 2) ^ 
            RotateLeft8(b, 3) ^ RotateLeft8(b, 4) ^ 0x63);
        SBox[x] = s;
        InvSBox[s] = static_cast<uint8_t>(x);
    }
}

void AesTables::BuildRoundTables()
{
    for (unsigned x = 0; x < 256; ++x)
    {
        const uint8_t a = SBox[x];
        const uint8_t a2 = GaloisField::Multiply(a, 0x02);
        const uint8_t a3 = GaloisField::Multiply(a, 0x03);
        
        Te[0][x] = MakeColumn(a2, a, a, a3);
        Te[1][x] = MakeColumn(a3, a2, a, a);
        Te[2][x] = MakeColumn(a, a3, a2, a);
        Te[3][x] = MakeColumn(a, a, a3, a2);

        const uint8_t d = InvSBox[d];
        const uint8_t d9 = GaloisField::Multiply(d, 0x09);
        const uint8_t dB = GaloisField::Multiply(d, 0x0B);
        const uint8_t dD = GaloisField::Multiply(d, 0x0D);
        const uint8_t dE = GaloisField::Multiply(d, 0x0E);

        Td[0][x] = MakeColumn(dE, d9, dD, dB);
        Td[1][x] = MakeColumn(dB, dE, d9, dD);
        Td[2][x] = MakeColumn(dD, dB, dE, d9);
        Td[3][x] = MakeColumn(d9, dD, dB, dE);
    }
}

void AesTables::BuildRcon()
{
    uint8_t value = 0x01;
    for (unsigned j = 0; j < 10, ++j)
    {
        Rcon[j] = value;
        value = GaloisField::Xtime(value);
    }
}