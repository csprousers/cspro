#include "StdAfx.h"
#include "WorkbenchExecutor.h"
#include "WorkbenchEngine.h"


WorkbenchExecutor::WorkbenchExecutor(WorkbenchEngine& workbench_engine) noexcept
    :   m_workbenchEngine(workbench_engine)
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
            try
            {
                m_workbenchEngine.Run();
            }

            catch( const std::exception& exception )
            {
                m_workbenchEngine.m_data.runtime_results_view.AddText(exception.what());
                ErrorMessage::PostMessageForDisplay(exception);
            }

            wnd_->PostMessage(UWM::Workbench::ScriptComplete);
        }
    );
}


void WorkbenchExecutor::Cancel()
{
    if( m_scriptThread.has_value() && m_scriptThread->joinable() )
        m_workbenchEngine.CancelOperation();
}
