#pragma once

#include <zEngineO/RuntimeDriver.h>


class WorkbenchRuntimeDriver : public RuntimeDriver
{
public:
    WorkbenchRuntimeDriver(WorkbenchData& data) noexcept;

    // paradata overrides
    bool LogTextIfParadataLogIsNotOpen() const noexcept override;

    // JavaScript overrides
    bool JavaScriptEvaluationAtRuntimeStartCanUseActionInvoker() const noexcept override;
    std::unique_ptr<JavaScript::Printer> CreateJavaScriptPrinter() override;

private:
    WorkbenchData& m_data;
};
