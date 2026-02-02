// stdafx.cpp : source file that includes just the standard includes
//	FEV_access.pch will be the pre-compiled header
//	stdafx.obj will contain the pre-compiled type information

#include "stdafx.h"
#include "IDriver.h"
#ifdef _DEBUG
#pragma message("Automatically linking with ElmoComApi_d.Lib")
#pragma comment(lib, "ElmoComApi_d.Lib")
#else
#pragma message("Automatically linking with ElmoComApi.Lib")
#pragma comment(lib, "ElmoComApi.Lib")
#endif

#pragma message("Automatically linking with can.Lib")
#pragma comment(lib, "canusbdrv.lib")


