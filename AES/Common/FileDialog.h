#pragma once

#include <string>

class FileDialog
{
public:
	static bool AskOpenFile(const std::wstring& title, std::wstring& path);

	static bool AskSaveFile(const std::wstring& title, std::wstring& path)
};