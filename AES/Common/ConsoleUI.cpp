#pragma once

#include "Plarform.h"
#include <string>
#include <vector>

class ConsoleUI
{
public:
	static void Initialize(const std::wstring& windowTitle);

	static size_t ReadChoice(const std::wstring& title, const std::vector<std::wstring>& options);

	static bool AskYesNo(const std::wstring& question);

	static std::vector<uint8_t> ReadHexBytes(const std::wstring& prompt, size_t byteCount);

	static std::wstring BytesToHex(const uint8_t* data, size_t length);

	static std::wstring ToHex64(uint8_t value);
	
	static void WaitForKey(const std::wstring& message);

private:
	static constexpr wchar_t KEY_BACKSPACE = 8;
	static constexpr wchar_t KEY_ENTER = 13;

	static wchar_t ReadKey();

	static void EraseChar();
};