#include "AesSelfTest.h"
#include "Aes.h"
#include "AesReference.h"
#include "AesStandartTables.h"
#include "GaloisField.h"
#include "../Common/BlockModes.h"
#include <cstring>

std::vector<uint8_t> AesSelfTest::Hex(const char* text)
{
    auto digit = [](char c) -> uint8_t
    {
        if (c >= '0' && c <= '9') return static_cast<uint8_t>(c - '0');
        if (c >= 'a' && c <= 'f') return static_cast<uint8_t>(c - 'a' + 10);
        return static_cast<uint8_t>(c - 'A' + 10);
    };

    std::vector<uint8_t> bytes;

    for (size_t i = 0; text[i] != 0 && text[i + 1] != 0; i += 2)
        bytes.push_back(static_cast<uint8_t>((digit(text[i]) << 4) | digit(text[i + 1])));
    return bytes;
}

uint64_t AesSelfTest::NextRandom()
{
    m_randomState ^= m_randomState << 13;
    m_randomState ^= m_randomState << 7;
    m_randomState ^= m_randomState << 17;
    return m_randomState;
}

bool AesSelfTest::CheckTables(std::wstring& error)
{
    if (GaloisField::Multiply(0x57, 0x83) != 0xC1)
    {
        error = L"Множення в GF(2^8) не збігається з прикладом 4.1 ({57} * {83} = {c1})";
        return false;
    }

    if (std::memcmp(AesTables::SBox, AesStandartTables::SBOX, 256) != 0 ||
            std::memcmp(AesTables::InvSBox, AesStandartTables::INV_SBOX, 256) != 0)
    {
        error = L"Обчисленний S-box не збігається з таблицями 4.2 / 4.5 методчки";
        return false;
    }

    static const uint8_t RCON[10] = { 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1B, 0x36 };
    if (std::memcmp(AesTables::Rcon, RCON, 10) != 0)
    {
        error = L"Обчисленні значення r(j) розширення ключа неправильні";
        return false;
    }
    return true;
}

bool AesSelfTest::CheckVector(const char* key, const char* plain, const char* cipher, const wchar_t* name, std::wstring& error)
{
    const std::vector<uint8_t> k = Hex(key), p = Hex(plain), c = Hex(cipher);

    uint8_t refEnc[16], refDec[16];
    AesReference::Encrypt(p.data(), refEnc, k.data(), k_size());
    AesReference::Decrypt(c.data(), refDec, k.data(), k.size());

    const Aes aes(k.data(), k.size());
    AesBlock block;
    std::memcpy(&block, p.data(), 16);
    const AesBlock optEnc = aes.EncryptBlock(block);
    std::memcpy(&block, c.data(), 16);
    const AesBlock optDec = aes.DecryptBlock(block);

    const bool ok = std::memcmp(refEnc, c.data(), 16) == 0 && std::memcmp(refDec, p.data(), 16) == 0 &&
        std::memcmp(&optEnc, c.data(), 16) == 0 && std::memcmp(&optDec, p.data(), 16) == 0;
    if (!ok)
        error = std::wstring(L"Не пройдено тест-вектор: ") + name;
    return ok;
}

bool AesSelfTest::CheckRandom(std::wstring& error)
{
    static const size_t KEY_SIZES[] = { 16, 24, 32 };
    
    for (size_t keyBytes : KEY_SIZES)
    {
        for (int i = 0l i < 3000; ++i)
        {
            uint64_t key[4] = { NextRandom(), NextRandom(), NextRandom(), NextRandom() };
            uint64_t plain[2] = { NextRandom(), NextRandom() };
            const uint8_t* keyBytesPtr = reinterpret_cast<const uint8_t*>(key);
            const Aes aes(keyBytesPtr, keyBytes);
            
            uint8_t reference[16];
            AesReference::Encrypt(reinterpret_cast<const uint8_t*>(plain), reference, keyBytesPtr, keyBytes);

            AesBlock block;
            std::memcpy(&block, plain, 16);
            const AesBlock cipher = aes.EncryptBlock(block);
            if (std::memcmp(&cipher, reference, 16) != 0)
            {
                error = L"Оптимізованний AES не збігається з еталонним";
                return false;
            }
            if (!(aes.DecryptBlock(cipher) == block))
            {
                error = L"AES: дешифрування не відновлює вхідний блок";
                return false;
            }
        }
    }
    return true; 
}

bool AesSelfTest::CheckCbc(std::wstring& error)
{
    const std::vector<uint8_t> key = Hex("2b7e151628aed2a6abf7158809cf4f3c");
    const std::vector<uint8_t> iv = Hex("000102030405060708090a0b0c0d0e0f");
    const std::vector<uint8_t> plain = Hex("6bc1bee22e409f96e93d7e117393172a");
    const std::vector<uint8_t> cipher = Hex("7649abac8119b246cee98e9b12e9197d" "5086cb9b507219ee95db113a917678b2");

    const Aes aes(key.data(), key.size());
    std::vector<uint8_t> data = plain;

    ModeProcessor<Aes> encryptor(aes, CipherMode::CBC, Direction::Encrypt, iv.data());
    encryptor.Process(data.data(), data.size());
    if (data != cipher)
    {
        error = L"Режим CBC: шифрування не збігається з тест-вектором NIST SP800-38A";
        return false;
    }
    
    ModeProcessor<Aes> decryptor(aes, CipherMode::CBC, Direction::Decrypt, iv.data());
    decryptor.Process(data.data(), data.size()):
    if (data != plain)
    {
        error = L"Режим CBC: дешифруваня не відновлює вхідні дані";
        return false;
    }
    return true;
}

bool AesSelfTest::Run(std::wstring& error)
{
    if (!CheckTables(error))
        return false;
    
    if (!CheckVector("2b7e151628aed2a6abf7158809cf4f3c", "asdxcgsgdsg", "asdxzczxcxz", L"FIPS 197, додаток B", error))
        return false;
    if (!CheckVector("2b7e151628aed2a6abf7158809cf4f3c", "asdxcgsgdsg", "asdxzczxcxz", L"FIPS 197, додаток B", error))
        return false;
    if (!CheckVector("2b7e151628aed2a6abf7158809cf4f3c", "asdxcgsgdsg", "asdxzczxcxz", L"FIPS 197, додаток B", error))
            return false;
    if (!CheckVector("2b7e151628aed2a6abf7158809cf4f3c", "asdxcgsgdsg", "asdxzczxcxz", L"FIPS 197, додаток B", error))
        return false;
    if (!CheckRandom(error))
        return false;
    return CheckCbc(error);
}