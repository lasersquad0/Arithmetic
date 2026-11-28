// TestTCPlugin.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <windows.h>
//#include <strsafe.h>
//#include "wcxhead.h"

void LoadDllPrintErrorMessage(const char* DllName)
{
	DWORD_PTR pArgs[] = {(DWORD_PTR)DllName, (DWORD_PTR)DllName };

	LPVOID lpMsgBuf;
	DWORD err = GetLastError();
	FormatMessageA(
		FORMAT_MESSAGE_ALLOCATE_BUFFER |
		FORMAT_MESSAGE_FROM_SYSTEM |
		FORMAT_MESSAGE_ARGUMENT_ARRAY,
		//FORMAT_MESSAGE_IGNORE_INSERTS,
		NULL,
		err,
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPSTR)&lpMsgBuf,
		0, (va_list*)pArgs);

	std::cout << (char*)lpMsgBuf << std::endl;

	LocalFree(lpMsgBuf);
}

