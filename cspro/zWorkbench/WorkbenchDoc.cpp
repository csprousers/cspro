#include "StdAfx.h"
#include "WorkbenchDoc.h"
#include "WorkbenchChildWnd.h"


namespace
{
    constexpr std::string_view WorkbenchDirectoryAndFileName_sv = "workbench";
}


IMPLEMENT_DYNCREATE(WorkbenchDoc, CDocument)


WorkbenchDoc::WorkbenchDoc()
    :   m_workbenchChildWnd(nullptr)
{
}


WorkbenchDoc::~WorkbenchDoc() = default;


void WorkbenchDoc::SetTitle(LPCTSTR /*lpszTitle*/)
{
    constexpr const wchar_t* Title = L"Logic Workbench";

#ifdef _DEBUG
    CString window_title;

    ASSERT(m_pDocTemplate->GetDocString(window_title, CDocTemplate::DocStringIndex::windowTitle) &&
           window_title == Title);
#endif

    __super::SetTitle(Title);
}


BOOL WorkbenchDoc::OnNewDocument()
{
    ASSERT(!IsModified());

    try
    {
        // workbench files will be stored in the CSPro's AppData directory
        m_workbenchDirectory = Path::Combine(GetAppDataPath(), WorkbenchDirectoryAndFileName_sv);

        if( !PortableFunctions::PathMakeDirectories(m_workbenchDirectory) )
            throw CSProException("The workbench cannot be opened due to errors creating: " + m_workbenchDirectory);

        // load the properties
        m_properties = std::make_unique<WorkbenchProperties>(
            PortableFunctions::CreateFilePath(m_workbenchDirectory, "properties.json")
        );

        // load the text sources
        auto create_workbench_file_path = [&](const std::string_view extension_sv)
        {
            return PortableFunctions::CreateFilePath(m_workbenchDirectory, WorkbenchDirectoryAndFileName_sv, extension_sv);
        };

        m_csTextSource = std::make_unique<TextSourceEditable>(
            create_workbench_file_path(FileExtensions::Logic),
            "// Logic Workbench: CSPro logic\n\ndisplay(\"Hello, World!\");\n"
        );

        m_jsTextSource = std::make_unique<TextSourceEditable>(
            create_workbench_file_path(FileExtensions::JavaScript),
            "// Logic Workbench: JavaScript\n\nprint(\"Hello, World!\");\n"
        );

        m_messageTextSource = std::make_unique<TextSourceEditable>(
            create_workbench_file_path(FileExtensions::Message),
            "// Logic Workbench: Messages\n"
        );
    }

    catch( const std::exception& exception )
    {
        ErrorMessage::PostMessageForDisplay(exception);
        return FALSE;
    }

    return TRUE;
}


void WorkbenchDoc::SaveTextSources()
{
    auto save_text_source = [](TextSourceEditable& text_source)
    {
        try
        {
            text_source.Save();
        }

        catch( const std::exception& exception )
        {
            ErrorMessage::PostMessageForDisplay(exception);
        }
    };

    save_text_source(*m_csTextSource);
    save_text_source(*m_jsTextSource);
    save_text_source(*m_messageTextSource);
}


void WorkbenchDoc::OnCloseDocument()
{
    // automatically save the workbench files when the workbench is closed
    SaveTextSources();

    __super::OnCloseDocument();
}


BOOL WorkbenchDoc::DoFileSave()
{
    SaveTextSources();

    return TRUE;
}


BOOL WorkbenchDoc::SaveModified()
{
    return ( GetWorkbenchChildWnd().SendMessage(UWM::Workbench::IsScriptRunningToPreventClose) == 0 );
}


const Application& WorkbenchDoc::GetApplication()
{
    return GetWorkbenchChildWnd().GetCompilationApplication();
}


const LogicSettings& WorkbenchDoc::GetLogicSettings()
{
    return m_properties->GetApplication().GetLogicSettings();
}


WorkbenchChildWnd& WorkbenchDoc::GetWorkbenchChildWnd()
{
    if( m_workbenchChildWnd == nullptr )
    {
        m_workbenchChildWnd = GetParentFrame<WorkbenchChildWnd>(*this);
        ASSERT(m_workbenchChildWnd != nullptr);
    }

    return *m_workbenchChildWnd;
}


ApplicationChildWnd* WorkbenchDoc::GetApplicationChildWnd()
{
    return &GetWorkbenchChildWnd();
}
