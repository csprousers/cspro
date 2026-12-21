#include "StdAfx.h"
#include "WorkbenchLogicView.h"
#include <zToolsO/WinSettings.h>


IMPLEMENT_DYNCREATE(WorkbenchLogicView, LogicView)


BEGIN_MESSAGE_MAP(WorkbenchLogicView, LogicView)
    ON_MESSAGE(UWM::Workbench::RefreshCode, OnRefreshCode)
END_MESSAGE_MAP()


WorkbenchLogicView::WorkbenchLogicView()
    :   m_viewingLogic(( WinSettings::Read<DWORD>(WinSettings::Type::WorkbenchViewLogic, 1) != 0 ))
{
}


WorkbenchDoc& WorkbenchLogicView::GetWorkbenchDoc()
{
    return *assert_cast<WorkbenchDoc*>(GetDocument());
}


void WorkbenchLogicView::OnUpdate(CView* const pSender, const LPARAM lHint, CObject* const pHint)
{
    __super::OnUpdate(pSender, lHint, pHint);

    switch( lHint )
    {
        case Hint::DesignerDocLoaded:
        {
            ASSERT(&GetWorkbenchDoc() == assert_cast<DesignerDoc*>(pHint));
            SendMessage(UWM::Workbench::RefreshCode);
            break;
        }

        case Hint::LogicSettingsChanged:
        {
            if( m_viewingLogic )
            {
                WorkbenchDoc& workbench_doc = GetWorkbenchDoc();
                m_logicCtrl->ToggleLexer(Lexers::GetLexer_Logic(workbench_doc.GetLogicSettings()));
            }

            break;
        }
    }
}


void WorkbenchLogicView::SetViewingLogic(const bool viewing_logic)
{
    if( viewing_logic == m_viewingLogic )
        return;

    m_viewingLogic = viewing_logic;
    WinSettings::Write<DWORD>(WinSettings::Type::WorkbenchViewLogic, m_viewingLogic);

    PostMessage(UWM::Workbench::RefreshCode);
}


std::shared_ptr<TextSourceEditable> WorkbenchLogicView::GetViewingTextSource()
{
    WorkbenchDoc& workbench_doc = GetWorkbenchDoc();

    std::shared_ptr<TextSourceEditable> text_source = m_viewingLogic
        ? workbench_doc.GetLogicTextSource()
        : workbench_doc.GetJavaScriptTextSource();
    ASSERT(text_source != nullptr);

    return text_source;
}


LRESULT WorkbenchLogicView::OnRefreshCode(WPARAM /*wParam*/, LPARAM /*lParam*/)
{
    WorkbenchDoc& workbench_doc = GetWorkbenchDoc();
    std::shared_ptr<TextSourceEditable> text_source = GetViewingTextSource();

    // remove any text source modifier currently in use
    RegisterTextSourceModifier(nullptr);

    // set the proper lexer
    m_logicCtrl->ToggleLexer(m_viewingLogic ?
        Lexers::GetLexer_Logic(workbench_doc.GetLogicSettings()) :
        SCLEX_JAVASCRIPT
    );

    // set the text
    m_logicCtrl->SetText(text_source->GetText());
    m_logicCtrl->EmptyUndoBuffer();
    m_logicCtrl->SetSavePoint();

    // enable code folding when possible
    ProcessCodeFolding(
        true // fold_procs
    );

    // add a new text source modifier
    RegisterTextSourceModifier(std::move(text_source));

    return 1;
}
