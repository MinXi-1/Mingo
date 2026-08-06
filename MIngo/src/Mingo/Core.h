#pragma once

#ifdef MG_PALTFORM_WIONDOWS
	#ifdef MG_BUILD_DLL
		#define MINGO_API __declspec(dllexport)
	#else
		#define MINGO_API __declspec(dllimport)
	#endif
#else
	#error Only in Windows!
#endif
