#include "StdAfx.h"
#include "WorkbenchChildWnd.h"
#include "WorkbenchApplicationLoader.h"
#include "WorkbenchEngine.h"
#include "WorkbenchExecutor.h"
#include "WorkbenchLogicView.h"
#include "WorkbenchPropertiesDlg.h"
#include <zUtilF/FocusRestorer.h>
#include <zDesignerF/CompilerOutputView.h>
#include <zDesignerF/resource_shared.h>
#include <zDesignerF/UWM.h>


namespace
{
    constexpr const wchar_t* WorkbenchBarStateKey = L"Bar States\\Workbench";
}


IMPLEMENT_DYNCREATE(WorkbenchChildWnd, ApplicationChildWnd)


BEGIN_MESSAGE_MAP(WorkbenchChildWnd, ApplicationChildWnd)
    ON_WM_MDIACTIVATE()
    ON_WM_DESTROY()
    ON_COMMAND(ID_PROPERTIES, OnProperties)
    //ON_UPDATE_COMMAND_UI(ID_PROPERTIES, WB_TODO) // what happens if a dialog box is open while a script is running?
    ON_COMMAND_RANGE(ID_VIEW_CSPRO_LOGIC, ID_VIEW_CSPRO_LOGIC, OnViewCode)
    ON_UPDATE_COMMAND_UI(ID_VIEW_CSPRO_LOGIC, OnUpdateViewCode)
    ON_COMMAND_RANGE(ID_VIEW_JAVASCRIPT, ID_VIEW_JAVASCRIPT, OnViewCode)
    ON_UPDATE_COMMAND_UI(ID_VIEW_JAVASCRIPT, OnUpdateViewCode)
    ON_MESSAGE(UWM::Designer::GoToLogicViewLine, GoToLogicViewLine)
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
    ASSERT(m_workbenchExecutor == nullptr);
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

    // restore the bar states from the previous session
    LoadSizeBarState(WorkbenchBarStateKey);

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


void WorkbenchChildWnd::OnDestroy()
{
    SaveSizeBarState(WorkbenchBarStateKey);

    __super::OnDestroy();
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

    // reset the engine so that it will be recreated with the
    // new settings when next compiling or running code
    m_workbenchEngine.reset();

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


LRESULT WorkbenchChildWnd::GoToLogicViewLine(const WPARAM wParam, const LPARAM lParam)
{
    const std::string& file_path = *reinterpret_cast<const std::string*>(wParam);
    const LPARAM& line_number_base1 = lParam;

    WorkbenchLogicView& workbench_logic_view = GetWorkbenchLogicView();

    // select the line when the file is in the current view
    if( file_path == workbench_logic_view.GetViewingTextSource()->GetFilePath() )
    {
        LogicCtrl* const logic_ctrl = workbench_logic_view.GetLogicCtrl();

        logic_ctrl->SetFocus();
        logic_ctrl->GotoLine(line_number_base1 - 1);
    }

    // if this file is not for the current view, see if this is for the other view
    else
    {
        WorkbenchDoc& workbench_doc = GetWorkbenchDoc();

        const std::shared_ptr<const TextSourceEditable> other_text_source =
            workbench_logic_view.IsViewingLogic() ?
            workbench_doc.GetJavaScriptTextSource() :
            workbench_doc.GetLogicTextSource();

        if( file_path != other_text_source->GetFilePath() )
            return ReturnProgrammingError(0);

        // switch to the other view (which happens via PostMessage)
        workbench_logic_view.SetViewingLogic(!workbench_logic_view.IsViewingLogic());

        // and then use this message again to select the line
        PostMessage(UWM::Designer::GoToLogicViewLine,
                    reinterpret_cast<WPARAM>(&other_text_source->GetFilePath()),
                    lParam);
    }

    return 1;
}


void WorkbenchChildWnd::OnUpdateScriptNotRunning(CCmdUI* const pCmdUI)
{
    pCmdUI->Enable(( m_workbenchExecutor == nullptr ));
}


LRESULT WorkbenchChildWnd::OnIsScriptRunningToPreventClose(WPARAM /*wParam*/, LPARAM /*lParam*/)
{
    if( m_workbenchExecutor == nullptr )
        return 0;

    if( !m_closeAfterScriptCompletion )
    {
        const int result = AfxMessageBox(
            L"The Logic Workbench is currently running a script and cannot be closed until it completes.\n\n"
            "Do you want to cancel the script and close the Logic Workbench?",
            MB_YESNO | MB_DEFBUTTON2 | MB_ICONQUESTION
        );

        if( m_workbenchExecutor != nullptr )
        {
            m_workbenchExecutor->Cancel();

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
    ASSERT(m_workbenchExecutor != nullptr);

    m_workbenchExecutor.reset();

    m_stopPending = false;

    if( m_closeAfterScriptCompletion )
        PostMessage(WM_CLOSE);

    return 1;
}


void WorkbenchChildWnd::OnCompile()
{
    ASSERT(m_workbenchExecutor == nullptr && !m_stopPending);

    // if it had focus, restore the focus to the source editor post-compilation
    FocusRestorer focus_restorer;
    focus_restorer.IfMatches(GetSourceLogicCtrl());

    Compile(false);
}


void WorkbenchChildWnd::OnRun()
{
    ASSERT(m_workbenchExecutor == nullptr && !m_stopPending);

    // if it had focus, restore the focus to the source editor post-run
    FocusRestorer focus_restorer;
    focus_restorer.IfMatches(GetSourceLogicCtrl());

    // save the files before running
    WorkbenchDoc& workbench_doc = GetWorkbenchDoc();
    workbench_doc.SaveTextSources();

    if( !Compile(true) )
        return;

    // prior to running the code, clear any previous text in the
    // Runtime Results view and switch to that tab
    ASSERT(m_logicDlgBar.GetRuntimeResultsView() != nullptr);
    m_logicDlgBar.GetRuntimeResultsView()->Clear();

    m_logicDlgBar.SelectRuntimeResultsTab();

    ASSERT(m_workbenchEngine != nullptr);
    m_workbenchExecutor = std::make_unique<WorkbenchExecutor>(*m_workbenchEngine);

    m_workbenchExecutor->Run(*this);
}


void WorkbenchChildWnd::OnStop()
{
    ASSERT(m_workbenchExecutor != nullptr && !m_stopPending);

    const int result = AfxMessageBox(
        L"Are you sure that want to cancel the script?",
        MB_YESNO | MB_DEFBUTTON2 | MB_ICONQUESTION
    );

    if( result == IDYES && m_workbenchExecutor != nullptr )
    {
        m_stopPending = true;
        m_workbenchExecutor->Cancel();
    }
}


void WorkbenchChildWnd::OnUpdateStop(CCmdUI* const pCmdUI)
{
    pCmdUI->Enable(( m_workbenchExecutor != nullptr &&
                     !m_stopPending ));
}


bool WorkbenchChildWnd::Compile(const bool run_mode)
{
    WorkbenchDoc& workbench_doc = GetWorkbenchDoc();
    const WorkbenchProperties& properties = workbench_doc.GetProperties();
    const WBProperties& wb_properties = properties.GetWBProperties();

    const bool process_logic = GetWorkbenchLogicView().IsViewingLogic();
    const bool process_js = ( !process_logic || wb_properties.evaluate_js_with_logic );

    std::shared_ptr<WorkbenchApplicationLoader> workbench_application_loader;
    std::string exception_text;

    try
    {
        if( m_workbenchEngine == nullptr )
        {
            ASSERT(m_logicDlgBar.GetRuntimeResultsView() != nullptr);

            m_workbenchEngine = std::make_unique<WorkbenchEngine>(
                *m_logicDlgBar.GetRuntimeResultsView()
            );
        }

        workbench_application_loader = std::make_unique<WorkbenchApplicationLoader>(
            m_workbenchEngine->GetWorkbenchData(),
            wb_properties.add_open_dictionaries ? GetOpenDictionaries() : nullptr,
            AppMessageFile(AppMessageFile::Type::User, workbench_doc.GetMessageTextSource()),
            process_logic ? workbench_doc.GetLogicTextSource() : nullptr,
            process_js ? std::make_unique<CodeFile>(CodeType::JavaScriptGlobal, workbench_doc.GetJavaScriptTextSource()) : nullptr
        );

        m_workbenchEngine->Compile(workbench_application_loader, properties);
    }

    catch( const Logic::ParserError& )
    {
        // the error should have already been reported
    }

    catch( const std::exception& exception )
    {
        exception_text = exception.what();
        ErrorMessage::PostMessageForDisplay(exception);
    }

    return ShowCompilationResults(run_mode, workbench_application_loader.get(), exception_text);
}


const Application& WorkbenchChildWnd::GetCompilationApplication()
{
    const Application* application = ( m_workbenchEngine != nullptr )
        ? m_workbenchEngine->GetWorkbenchData().application.get()
        : nullptr;

    if( application == nullptr )
    {
        ASSERT(false);
        const WorkbenchProperties& properties = GetWorkbenchDoc().GetProperties();
        application = &properties.GetApplication();
    }

    return *application;
}


bool WorkbenchChildWnd::ShowCompilationResults(const bool run_mode, WorkbenchApplicationLoader* const workbench_application_loader,
                                               const std::string& exception_text)
{
    ASSERT(!exception_text.empty() || workbench_application_loader != nullptr);

    const bool had_errors = ( !exception_text.empty() ||
                              workbench_application_loader->HasErrors() );

    WorkbenchDoc& workbench_doc = GetWorkbenchDoc();

    WorkbenchLogicView& workbench_logic_view = GetWorkbenchLogicView();
    workbench_logic_view.GetLogicCtrl()->ClearErrorAndWarningMarkers();

    CompilerOutputView& compiler_output_view = m_logicDlgBar.GetCompilerOutputView();
    compiler_output_view.ClearLogicErrors();

    std::string compilation_results;

    // add the parser messages
    if( workbench_application_loader != nullptr )
    {
        struct LastCompilationUnitData { const std::string& file_path; std::string message_prefix; LogicCtrl* logic_ctrl_to_add_markers; };
        std::optional<LastCompilationUnitData> last_compilation_unit_name_data;

        for( const Logic::ParserMessage& parser_message : workbench_application_loader->GetParserMessages() )
        {
            ASSERT(parser_message.line_number >= 1 || parser_message.compilation_unit_name.empty());

            std::string full_message_text =
                ( parser_message.type == Logic::ParserMessage::Type::Error )   ? "ERROR" :
                ( parser_message.type == Logic::ParserMessage::Type::Warning ) ? "WARNING" :
                                                                                 "DEPRECATION";

            if( std::holds_alternative<Logic::ParserMessage::MessageFile>(parser_message.extended_location) )
            {
                full_message_text.append("(Messages, ");
            }

            else if( parser_message.compilation_unit_name.empty() )
            {
                ASSERT(parser_message.line_number == 0);
                full_message_text.append("(Application");
            }

            else
            {
                if( !last_compilation_unit_name_data.has_value() ||
                    last_compilation_unit_name_data->file_path != parser_message.compilation_unit_name )
                {
                    const bool is_logic = ( workbench_doc.GetLogicTextSource()->GetFilePath() == parser_message.compilation_unit_name );

                    last_compilation_unit_name_data.emplace(LastCompilationUnitData {
                        .file_path = parser_message.compilation_unit_name,
                        .message_prefix = is_logic ? "(Logic, " : "(JavaScript, ",
                        .logic_ctrl_to_add_markers = ( is_logic == workbench_logic_view.IsViewingLogic() ) ? workbench_logic_view.GetLogicCtrl() : nullptr
                    });
                }

                full_message_text.append(last_compilation_unit_name_data->message_prefix);

                // add the marker when viewing the code where this code originates
                if( last_compilation_unit_name_data->logic_ctrl_to_add_markers != nullptr )
                {
                    last_compilation_unit_name_data->logic_ctrl_to_add_markers->AddErrorOrWarningMarker(
                        ( parser_message.type == Logic::ParserMessage::Type::Error ),
                        int32_cast(parser_message.line_number - 1)
                    );
                }
            }

            if( parser_message.line_number >= 1 )
                full_message_text.append(IntToString(parser_message.line_number));

            full_message_text.append("): ")
                             .append(parser_message.message_text);

            ASSERT(!SO::ContainsNewlineCharacter(full_message_text));

            SO::AppendWithSeparator(compilation_results, full_message_text, SO::Newline_lf_sv);

            compiler_output_view.AddLogicError(parser_message);
        }
    }

    // add any exception text as the final error
    if( !exception_text.empty() )
    {
        SO::AppendWithSeparator(compilation_results, "ERROR: " + exception_text, SO::Newline_lf_sv);
    }

    else if( compilation_results.empty() )
    {
        compilation_results = "Compile Successful at " + UTF8_TODO::GetUtf8(CTime::GetCurrentTime().Format(_T("%X")));
    }

    compiler_output_view.GetLogicCtrl()->SetReadOnlyText(compilation_results);

    // when running, don't select the Compiler Output tab when there are no
    // errors because the Runtime Results tab will immediately be selected;
    // avoiding this selection prevents an unnecessary flicker
    if( had_errors || !run_mode )
        m_logicDlgBar.SelectCompilerOutputTab();

    if( had_errors )
        AfxMessageBox(L"Compile Failed!");

    return !had_errors;
}


std::shared_ptr<const std::vector<std::shared_ptr<CDataDict>>> WorkbenchChildWnd::GetOpenDictionaries()
{
    if( m_dictionaries == nullptr )
    {
        m_dictionaries = std::make_unique<std::vector<std::shared_ptr<CDataDict>>>();

        if( WindowsDesktopMessage::Send(UWM::Designer::CreateCopiesOfOpenDictionaries, m_dictionaries.get()) == 0 )
            throw CSProException("There was an error accessing the dictionaries.");
    }

    return m_dictionaries;
}
