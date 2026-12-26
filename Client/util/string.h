#pragma once

#include <string.h>
#include <string>

namespace std {
	static void to_lower(char* text)
	{
		for (int i = 0; i < (int)strlen(text); i++) {
			if (text[i] >= 'A' && text[i] <= 'Z') {
				text[i] += 'a' - 'A';
			}
		}
	}
	static void to_upper(char* text)
	{
		for (int i = 0; i < (int)strlen(text); i++) {
			if (text[i] >= 'a' && text[i] <= 'z') {
				text[i] -= 'a' - 'A';
			}
		}
	}
	static std::string to_string(bool value)
	{
		char tmp[128];
		sprintf( tmp, "%s", value ? "TRUE" : "FALSE" );
		return std::string(tmp);
	}
	static std::string to_string(int value)
	{
		char tmp[128];
		sprintf(tmp, "%d", value);
		return std::string(tmp);
	}
	static std::string to_string(UINT value)
	{
		char tmp[128];
		sprintf(tmp, "%u", value);
		return std::string(tmp);
	}
	static std::string sprintf(char const* const _Format, ...)
	{
		std::string _Result;
		char tmp[8192];
		va_list _ArgList;
		va_start(_ArgList, _Format);

		_vsprintf_l(tmp, _Format, NULL, _ArgList);
		_Result.assign(tmp);

		va_end(_ArgList);
		return _Result;
	}
	
	static std::string to_string(const std::wstring& wstr)
	{
		std::string str;
		size_t size;
		str.resize(wstr.length());
		wcstombs_s(&size, &str[0], str.size() + 1, wstr.c_str(), wstr.size());
		return str;
	}

	static std::wstring to_wstring(const std::string& str)
	{
		std::wstring wstr;
		size_t size;
		wstr.resize(str.length());
		mbstowcs_s(&size, &wstr[0], wstr.size() + 1, str.c_str(), str.size());
		return wstr;
	}
}