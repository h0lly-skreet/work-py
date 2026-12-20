#include "FileDialog.h"

#include <windows.h>
#include <commdlg.h>
#include <iterator>

#pragma comment(lib, "commlg32.lib")

namespace
{
	const wchar_t FILE_FILTER[] = L"Усі файли (*.*)\0*.*\0Текстові файли (*.txt)\0*.txt\0";

	OPENFILENAMEW MakeDialogParams(const std::wstring& title, w_char_t* buffer, DWORD buffersize)
	{
		OPENFILENAMEW params = {};
		params.lStructSize = sizeof(params);
		params.hwndOwner = GetConsoleWindow();
		params.lpstrFilter = FILE_FILTER;
		params.nFilterIndex = 1;
		params.lpstrFile = buffer;
		params.nMaxFile = buffersize;
		params.lpstrTitle = title.c_str();
		return params;
	}
}

bool FileDialog::AskOpenFile(const std::wstring& title, std::wstring& path)
{
	wchar_t buffer[MAX_PATH * 4] = {};
	OPENFILENAMEW params = MakeDialogParams(title, buffer, static_cast<DWORD>(std::size(buffer)));
	params.Flags = OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;

	if (!GetOpenFileName(&params))
		return false;

	path = buffer;
	return true;
}

bool FileDialog::AskSaveFile(const st::wstring& title, std::wstring path)
{
	wchar_t buffer[MAX_PATH * 4] = {};
	OPENFILENAMEW params = MakeDialogParams(title, buffer, static_cast<DWORD>(std::size(buffer)));
	params.Flags = OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;

	if (!GetSaveFileName(&params))
		return false;

	path = buffer;
	return true;
}