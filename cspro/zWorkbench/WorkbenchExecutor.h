#pragma once

#include <zToolsO/CancelFlag.h>
#include <thread>


class WorkbenchExecutor
{
public:
    WorkbenchExecutor();
    ~WorkbenchExecutor() noexcept;

    // Runs the workbench script in a thread, posting the
    // UWM::Workbench::ScriptComplete message to the window when complete.
    // Once this message is received, it is expected that this object is destructed.
    void Run(CWnd& wnd);

    // Sets the cancelation flag.
    void Cancel();

private:
    void RunScript();

private:
    CancelFlag m_cancelFlag;
    std::optional<std::thread> m_scriptThread;
};
