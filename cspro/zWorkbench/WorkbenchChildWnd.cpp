#include "StdAfx.h"
#include "WorkbenchChildWnd.h"
#include "WorkbenchExecutor.h"
#include "WorkbenchLogicView.h"
#include "WorkbenchPropertiesDlg.h"
#include <zDesignerF/resource_shared.h>
#include <zDesignerF/UWM.h>


IMPLEMENT_DYNCREATE(WorkbenchChildWnd, ApplicationChildWnd)


BEGIN_MESSAGE_MAP(WorkbenchChildWnd, ApplicationChildWnd)
    ON_WM_MDIACTIVATE()
    ON_COMMAND(ID_PROPERTIES, OnProperties)
    ON_COMMAND_RANGE(ID_VIEW_CSPRO_LOGIC, ID_VIEW_CSPRO_LOGIC, OnViewCode)
    ON_UPDATE_COMMAND_UI(ID_VIEW_CSPRO_LOGIC, OnUpdateViewCode)
    ON_COMMAND_RANGE(ID_VIEW_JAVASCRIPT, ID_VIEW_JAVASCRIPT, OnViewCode)
    ON_UPDATE_COMMAND_UI(ID_VIEW_JAVASCRIPT, OnUpdateViewCode)
    ON_MESSAGE(UWM::Workbench::IsScriptRunningToPreventClose, OnIsScriptRunningToPreventClose)
    ON_MESSAGE(UWM::Workbench::ScriptComplete, OnScriptComplete)
    ON_COMMAND(ID_COMPILE, OnCompile)
    ON_UPDATE_COMMAND_UI(ID_COMPILE, OnUpdateScriptNotRunning)
    ON_COMMAND(ID_RUN, OnRun)
    ON_UPDATE_COMMAND_UI(ID_RUN, OnUpdateScriptNotRunning)
    ON_COMMAND(ID_STOP, OnStop)
    ON_UPDATE_COMMAND_UI(ID_STOP, OnUpdateStop)
END_MESSAGE_MAP()


WorkbenchChildWnd::WorkbenchChildWnd()
    :   m_workbenchLogicView(nullptr),
        m_stopPending(false),
        m_closeAfterScriptCompletion(false)
{
}


WorkbenchChildWnd::~WorkbenchChildWnd()
{
    ASSERT(m_scriptExecutor == nullptr);
}


BOOL WorkbenchChildWnd::Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName,
                               const DWORD dwStyle/* = WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW*/, const RECT& rect/* = rectDefault*/,
                               CMDIFrameWnd* const pParentWnd/* = nullptr*/, CCreateContext* const pContext/* = nullptr*/)
{
    if( !__super::Create(lpszClassName, lpszWindowName, dwStyle, rect, pParentWnd, pContext) )
        return FALSE;

    EnableDocking(CBRS_ALIGN_ANY);

    // create the compiler output, runtime results, and messages tabs
    constexpr bool use_runtime_results = true;

    if( !m_logicDlgBar.CreateAndDock(this, pContext->m_pCurrentDoc, use_runtime_results) )
        return FALSE;

    // create the reference window
    if( !m_logicReferenceWnd.CreateAndDock(this, pContext->m_pCurrentDoc) )
        return FALSE;

    return TRUE;
}


WorkbenchDoc& WorkbenchChildWnd::GetWorkbenchDoc()
{
    return *assert_cast<WorkbenchDoc*>(GetActiveDocument());
}


WorkbenchLogicView& WorkbenchChildWnd::GetWorkbenchLogicView()
{
    if( m_workbenchLogicView == nullptr )
    {
        m_workbenchLogicView = GetFirstView<WorkbenchLogicView>(GetActiveDocument());
        ASSERT(m_workbenchLogicView != nullptr);
    }

    return *m_workbenchLogicView;
}


LogicView* WorkbenchChildWnd::GetSourceLogicView()
{
    return &GetWorkbenchLogicView();
}


LogicCtrl* WorkbenchChildWnd::GetSourceLogicCtrl()
{
    return GetWorkbenchLogicView().GetLogicCtrl();
}


void WorkbenchChildWnd::OnMDIActivate(const BOOL bActivate, CWnd* const pActivateWnd, CWnd* const pDeactivateWnd)
{
    __super::OnMDIActivate(bActivate, pActivateWnd, pDeactivateWnd);

    // reset the cached queried dictionaries so that we requery them in case
    // they are modified while the workbench is not open
    if( !bActivate )
        m_dictionaries.reset();

    WindowsDesktopMessage::Send(bActivate ? UWM::Designer::ShowToolbar : UWM::Designer::HideToolbar, 0, this);
}


void WorkbenchChildWnd::OnProperties()
{
    WorkbenchProperties& properties = GetWorkbenchDoc().GetProperties();

    WorkbenchPropertiesDlgRunner properties_dlg_runner(properties);

    std::tuple<std::optional<Application>, std::optional<WBProperties>> modified_application_and_properties = properties_dlg_runner.ShowDialog();

    if( !std::get<0>(modified_application_and_properties).has_value() &&
        !std::get<1>(modified_application_and_properties).has_value() )
    {
        return;
    }

    bool logic_settings_changed = false;

    if( std::get<0>(modified_application_and_properties).has_value() )
    {
        logic_settings_changed = ( std::get<0>(modified_application_and_properties)->GetLogicSettings() != properties.GetApplication().GetLogicSettings() );
        properties.SetApplication(std::move(*std::get<0>(modified_application_and_properties)));
    }

    if( std::get<1>(modified_application_and_properties).has_value() )
        properties.SetWBProperties(std::move(*std::get<1>(modified_application_and_properties)));

    properties.SaveProperties();

    if( logic_settings_changed )
        GetActiveDocument()->UpdateAllViews(nullptr, Hint::LogicSettingsChanged);
}


void WorkbenchChildWnd::OnViewCode(const UINT nID)
{
    const bool is_logic = ( nID == ID_VIEW_CSPRO_LOGIC );
    ASSERT(is_logic || nID == ID_VIEW_JAVASCRIPT);

    WorkbenchLogicView& workbench_logic_view = GetWorkbenchLogicView();
    workbench_logic_view.SetViewingLogic(is_logic);
}


void WorkbenchChildWnd::OnUpdateViewCode(CCmdUI* const pCmdUI)
{
    const bool is_logic = ( pCmdUI->m_nID == ID_VIEW_CSPRO_LOGIC );
    ASSERT(is_logic || pCmdUI->m_nID == ID_VIEW_JAVASCRIPT);

    const WorkbenchLogicView& workbench_logic_view = GetWorkbenchLogicView();
    pCmdUI->SetCheck(( is_logic == workbench_logic_view.IsViewingLogic() ));
}


void WorkbenchChildWnd::OnUpdateScriptNotRunning(CCmdUI* const pCmdUI)
{
    pCmdUI->Enable(( m_scriptExecutor == nullptr ));
}


LRESULT WorkbenchChildWnd::OnIsScriptRunningToPreventClose(WPARAM /*wParam*/, LPARAM /*lParam*/)
{
    if( m_scriptExecutor == nullptr )
        return 0;

    if( !m_closeAfterScriptCompletion )
    {
        const int result = AfxMessageBox(
            L"The Logic Workbench is currently running a script and cannot be closed until it completes.\n\n"
            "Do you want to cancel the script and close the Logic Workbench?",
            MB_YESNO | MB_DEFBUTTON2 | MB_ICONQUESTION
        );

        if( m_scriptExecutor != nullptr )
        {
            m_scriptExecutor->Cancel();

            if( result == IDYES )
                m_closeAfterScriptCompletion = true;
        }

        // if the script completed while the dialog was up, potentially close the dialog
        else if( result == IDYES )
        {
            PostMessage(WM_CLOSE);
        }
    }

    return 1;
}


LRESULT WorkbenchChildWnd::OnScriptComplete(WPARAM /*wParam*/, LPARAM /*lParam*/)
{
    ASSERT(m_scriptExecutor != nullptr);

    m_scriptExecutor.reset();

    m_stopPending = false;

    if( m_closeAfterScriptCompletion )
        PostMessage(WM_CLOSE);

    return 1;
}


void WorkbenchChildWnd::OnCompile()
{
    ASSERT(m_scriptExecutor == nullptr && !m_stopPending);

    AfxMessageBox(L"WB_TODO OnCompile");
}


void WorkbenchChildWnd::OnRun()
{
    ASSERT(m_scriptExecutor == nullptr && !m_stopPending);

    // save the files before running
    WorkbenchDoc& workbench_doc = GetWorkbenchDoc();
    workbench_doc.SaveTextSources();

    m_scriptExecutor = std::make_unique<WorkbenchExecutor>();

    m_scriptExecutor->Run(*this);
}


void WorkbenchChildWnd::OnStop()
{
    ASSERT(m_scriptExecutor != nullptr && !m_stopPending);

    const int result = AfxMessageBox(
        L"Are you sure that want to cancel the script?",
        MB_YESNO | MB_DEFBUTTON2 | MB_ICONQUESTION
    );

    if( result == IDYES && m_scriptExecutor != nullptr )
    {
        m_stopPending = true;
        m_scriptExecutor->Cancel();
    }
}


void WorkbenchChildWnd::OnUpdateStop(CCmdUI* const pCmdUI)
{
    pCmdUI->Enable(( m_scriptExecutor != nullptr &&
                     !m_stopPending ));
}


std::shared_ptr<const std::vector<std::shared_ptr<const CDataDict>>> WorkbenchChildWnd::GetOpenDictionaries()
{
    if( m_dictionaries == nullptr )
    {
        m_dictionaries = std::make_unique<std::vector<std::shared_ptr<const CDataDict>>>();

        if( WindowsDesktopMessage::Send(UWM::Designer::CreateCopiesOfOpenDictionaries, m_dictionaries.get()) == 0 )
            throw CSProException("There was an error accessing the dictionaries.");
    }

    return m_dictionaries;
}
