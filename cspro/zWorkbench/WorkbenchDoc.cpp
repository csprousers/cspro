#include "StdAfx.h"
#include "WorkbenchDoc.h"
#include "WorkbenchChildWnd.h"
#include <zUtilO/TextSourceEditable.h>
#include <zUtilF/DocViewIterators.h>


namespace
{
    constexpr std::string_view WorkbenchDirectoryName_sv = "workbench";
    constexpr std::string_view MessageFileName_sv        = "workbench.mgf";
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
    try
    {
        // workbench files will be stored in the CSPro's AppData directory
        m_workbenchDirectory = Path::Combine(GetAppDataPath(), WorkbenchDirectoryName_sv);

        if( !PortableFunctions::PathMakeDirectories(m_workbenchDirectory) )
            throw CSProException("The workbench cannot be opened due to errors creating: " + m_workbenchDirectory);
    }

    catch( const std::exception& exception )
    {
        ErrorMessage::PostMessageForDisplay(exception);
        return FALSE;
    }

    return TRUE;
}


std::shared_ptr<TextSourceEditable> WorkbenchDoc::GetMessageTextSource()
{
    if( m_messageTextSource == nullptr )
    {
        m_messageTextSource = std::make_unique<TextSourceEditable>(
            PortableFunctions::CreateFilePath(m_workbenchDirectory, WorkbenchDirectoryName_sv, FileExtensions::Message),
            "// Logic Workbench messages\n"
        );
    }

    return m_messageTextSource;
}


WorkbenchChildWnd* WorkbenchDoc::GetWorkbenchChildWnd()
{
    if( m_workbenchChildWnd == nullptr )
        m_workbenchChildWnd = GetParentFrame<WorkbenchChildWnd>(*this);

    return m_workbenchChildWnd;
}


ApplicationChildWnd* WorkbenchDoc::GetApplicationChildWnd()
{
    return GetWorkbenchChildWnd();
}
