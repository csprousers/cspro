#include "StdAfx.h"
#include "zWorkbench.h"


static AFX_EXTENSION_MODULE zWorkbenchDLL = { NULL, NULL };


extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID /*lpReserved*/)
{
    if( dwReason == DLL_PROCESS_ATTACH )
    {
        TRACE0("zWorkbench.DLL Initializing!\n");

        // Extension DLL one-time initialization
        if( !AfxInitExtensionModule(zWorkbenchDLL, hInstance) )
            return 0;

        // Insert this DLL into the resource chain
        new CDynLinkLibrary(zWorkbenchDLL);
    }

    else if( dwReason == DLL_PROCESS_DETACH )
    {
        TRACE0("zWorkbench.DLL Terminating!\n");

        // Terminate the library before destructors are called
        AfxTermExtensionModule(zWorkbenchDLL);
    }

    return 1;   // ok
}
