#pragma once

#include <thread>

class WorkbenchEngine;


class WorkbenchExecutor
{
public:
    WorkbenchExecutor(WorkbenchEngine& workbench_engine) noexcept;
    ~WorkbenchExecutor() noexcept;

    // Runs the workbench script in a thread, posting the
    // UWM::Workbench::ScriptComplete message to the window when complete.
    // Once this message is received, it is expected that this object is destructed.
    void Run(CWnd& wnd);

    // Sets the cancelation flag.
    void Cancel();

private:
    WorkbenchEngine& m_workbenchEngine;
    std::optional<std::thread> m_scriptThread;
    bool m_operationCanceled;
};
