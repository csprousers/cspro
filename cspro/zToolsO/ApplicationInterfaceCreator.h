#pragma once

#include <zToolsO/ApplicationInterface.h>

#ifdef WIN32
#include <zEngineF/WindowsApplicationInterface.h>
#else
#include <zPlatformO/PlatformInterface.h>
#endif


inline cs::non_null_shared_or_raw_ptr<ApplicationInterface> ApplicationInterface::Create()
{
#ifdef WIN32
    return std::make_unique<WindowsApplicationInterface>();
#elif defined(ANDROID)
    return PlatformInterface::GetInstance()->GetApplicationInterface();
#elif defined(WASM)
    throw CSProException("WASM_TODO: create an ApplicationInterface");
#else
    static_assert(false);
#endif
}
