#pragma once


#ifdef CSPRO_NO_DLLS
    #define ZWORKBENCH_API
#elif defined(ZWORKBENCH_EXPORTS)
    #define ZWORKBENCH_API __declspec(dllexport)
#else
    #define ZWORKBENCH_API __declspec(dllimport)
#endif
