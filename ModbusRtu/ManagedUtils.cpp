#include "ManagedUtils.h"

using namespace std;
using namespace System;

System::String^ GetCurrTimeStamp()
{
	return DateTime::Now.ToString("yyyy.MM.dd—HH:mm:ss:fff");
}

DWORD mStringToDword(String^ str)
{
	try
	{
		unsigned long val = Convert::ToUInt32(str);

		return static_cast<DWORD>(val);
	}
	catch (FormatException^) {}
	catch (OverflowException^) {}

	return 0;
}
