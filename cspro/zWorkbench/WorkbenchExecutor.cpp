#include "StdAfx.h"
#include "WorkbenchExecutor.h"


WorkbenchExecutor::WorkbenchExecutor()
{
}


WorkbenchExecutor::~WorkbenchExecutor() noexcept
{
    try
    {
        if( m_scriptThread.has_value() )
        {
            ASSERT(m_scriptThread->joinable());
            m_scriptThread->join();
        }
    }
    catch(...) { ASSERT(false); }
}


void WorkbenchExecutor::Run(CWnd& wnd)
{
    ASSERT(!m_scriptThread.has_value());

    m_scriptThread.emplace(
        [this, wnd_ = &wnd]()
        {
            RunScript();
            wnd_->PostMessage(UWM::Workbench::ScriptComplete);
        }
    );
}


void WorkbenchExecutor::Cancel()
{
    if( m_scriptThread.has_value() && m_scriptThread->joinable() )
        m_cancelFlag = true;
}


void WorkbenchExecutor::RunScript()
{
    // WB_TODO
}
