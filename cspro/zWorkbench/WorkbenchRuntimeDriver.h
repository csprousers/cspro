#pragma once

#include <zEngineO/RuntimeDriver.h>


class WorkbenchRuntimeDriver : public RuntimeDriver
{
public:
    bool LogTextIfParadataLogIsNotOpen() const noexcept;
};
