#include <iomanip>
#include "Utils.h"

using namespace std;
using namespace System;

string GetTimeStamp()
{
	time_t now = time(nullptr);
	struct tm tm_now;
	localtime_s(&tm_now, &now);

	char buffer[20];
	strftime(buffer, sizeof(buffer), "%Y.%m.%d—%H:%M:%S", &tm_now);

	return string(buffer);
}

//...
DWORD StringToDword(const string& str)
{
	try
	{
		size_t pos;
		unsigned long val = stoul(str, &pos);

		if (pos != str.length())
		{
			throw
				invalid_argument("Is not a numbers string...");
		}

		if (val > MAXDWORD)
		{
			throw
				out_of_range("The value is too high for the DWORD");
		}

		return static_cast<DWORD>(val);
	}
	catch (const invalid_argument&)
	{

	}
	catch (const out_of_range&)
	{

	}

	return 0;
}

std::string ShowLastError()
{
	DWORD lastError = GetLastError();

	if (lastError == 0)
		return string();

	LPSTR lpszSysMsg = nullptr;
	DWORD langId = MAKELANGID(LANG_NEUTRAL, SUBLANG_NEUTRAL);
	size_t size = FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS | FORMAT_MESSAGE_ALLOCATE_BUFFER, NULL, lastError, langId, (LPSTR)&lpszSysMsg, 0, NULL);

	std::string message(lpszSysMsg, size);
	LocalFree(lpszSysMsg);

	return message;
}
