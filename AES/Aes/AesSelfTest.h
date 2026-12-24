#pragma once
#include "../Common/Platform.h"
#include <string>
#include <vector>

class AesSelfTest
{
public:
    bool Run(std::wstring& error);

private:
    static std::vector<uint8_t> Hex(const char* text);

    bool CheckTables(std::wstring& error);
    bool CheckVector(const char* key, const char* plain, const char* cipher, const wchar_t* name, std::wstring& error);
    bool CheckRandom(std::wstring& error);
    bool CheckCbc(std::wstring& error);

    uint64_t NextRandom();
    uint64_t m_randomState = 0x9E3779B97F4A7C15ull;
};