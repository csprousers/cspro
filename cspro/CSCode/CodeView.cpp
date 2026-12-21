#include "StdAfx.h"
#include "CodeView.h"
#include "ProcessorActionInvoker.h"
#include "ProcessorJson.h"
#include "ProcessorMessages.h"


IMPLEMENT_DYNCREATE(CodeView, LogicView)

BEGIN_MESSAGE_MAP(CodeView, LogicView)

    // Run menu
    ON_COMMAND(ID_RUN_COMPILE_OR_VALIDATE, OnRunCompileOrValidate)
    ON_UPDATE_COMMAND_UI(ID_RUN_COMPILE_OR_VALIDATE, OnUpdateRunCompileOrValidate)

    ON_COMMAND(ID_RUN_VALIDATE_JSON_ONLY, OnRunValidateJsonOnly)
    ON_UPDATE_COMMAND_UI(ID_RUN_VALIDATE_JSON_ONLY, OnUpdateRunValidateJsonOnly)

    ON_COMMAND_RANGE(ID_RUN_FORMAT_JSON, ID_RUN_COMPRESS_JSON, OnRunFormatJson)
    ON_UPDATE_COMMAND_UI_RANGE(ID_RUN_FORMAT_JSON, ID_RUN_COMPRESS_JSON, OnUpdateRunFormatJson)

    ON_COMMAND(ID_RUN_CSPRO_DOWNGRADE_SPEC_FILE, OnRunSpecFileDowngrade)
    ON_UPDATE_COMMAND_UI(ID_RUN_CSPRO_DOWNGRADE_SPEC_FILE, OnUpdateRunSpecFileDowngrade)

END_MESSAGE_MAP()


std::variant<const CDocument*, std::string> CodeView::GetDocumentOrTitleForBuildWnd() const
{
    return GetDocument();
}


void CodeView::RefreshLogicControlLexer()
{
    const LanguageSettings& view_language_settings = GetLanguageSettings();
    LogicCtrl* const logic_ctrl = GetLogicCtrl();

    // set the proper lexer
    logic_ctrl->InitLogicControl(
        true, // show_line_numbers
        view_language_settings.CanCompileOrValidateCode(), // show_error_markers
        view_language_settings.GetLexerLanguage()
    );

    // enable code folding when possible
    ProcessCodeFolding(
        true // fold_procs
    );

    // update the margin as it tended to initially be too wide
    UpdateLineNumberMarginWidth(true);

    // recolorize the entire document
    logic_ctrl->ColorizeEntireDocument();
}


void CodeView::OnInitialUpdate()
{
    const CodeDoc& code_doc = GetCodeDoc();

    OnInitialUpdateWorker(code_doc.GetInitialText());

    // make sure multiple code views are created (if appropriate)
    GetParentFrame()->PostMessage(UWM::CSCode::SyncCodeFrameSplitter);
}


void CodeView::OnInitialUpdateWorker(const cs::string_sz initial_text)
{
    __super::OnInitialUpdate();

    // set up the logic control
    RefreshLogicControlLexer();

    // set the text
    LogicCtrl* const logic_ctrl = GetLogicCtrl();
    logic_ctrl->SetText(initial_text);
    logic_ctrl->EmptyUndoBuffer();
    logic_ctrl->SetSavePoint();
}


void CodeView::OnSavePointReached(_Inout_ Scintilla::NotificationData* /*pSCNotification*/)
{
    CodeDoc& code_doc = GetCodeDoc();
    code_doc.SetModifiedFlag(FALSE, this);
}


void CodeView::OnSavePointLeft(_Inout_ Scintilla::NotificationData* /*pSCNotification*/)
{
    CodeDoc& code_doc = GetCodeDoc();
    code_doc.SetModifiedFlag(TRUE, this);
}


void CodeView::OnRunCompileOrValidate()
{
    const LanguageSettings& view_language_settings = GetLanguageSettings();
    const LanguageType view_language_type = view_language_settings.GetLanguageType();

    if( view_language_type == LanguageType::JavaScript )
    {
        CodeDoc& code_doc = GetCodeDoc();
        code_doc.GetJavaScriptProcessor().Compile();
    }

    else if( view_language_type == LanguageType::Json )
    {
        ProcessorJson::ValidateJson(*this);
    }

    else if( view_language_type == LanguageType::CSProActionInvoker )
    {
        ProcessorActionInvoker::ValidateJson(*this);
    }

    else if( view_language_type == LanguageType::CSProMessages )
    {
        ProcessorMessages::Compile(*this);
    }

    else if( view_language_type == LanguageType::CSProSpecFileJson )
    {
        ProcessorJson::ValidateSpecFile(*this);
    }

    else
    {
        ASSERT(view_language_settings.CanCompileCode());
        // CODE_TODO compile CSPro
    }
}


void CodeView::OnUpdateRunCompileOrValidate(CCmdUI* const pCmdUI)
{
    const CodeDoc& code_doc = GetCodeDoc();
    const LanguageSettings& view_language_settings = GetLanguageSettings();

    pCmdUI->Enable(!code_doc.IsRunOperationInProgress() &&
                   view_language_settings.CanCompileOrValidateCode());
}


void CodeView::OnRunValidateJsonOnly()
{
    ProcessorJson::ValidateJson(*this);
}


void CodeView::OnUpdateRunValidateJsonOnly(CCmdUI* const pCmdUI)
{
    const LanguageSettings& view_language_settings = GetLanguageSettings();

    pCmdUI->Enable(view_language_settings.GetLanguageType() == LanguageType::CSProSpecFileJson);
}


void CodeView::OnRunFormatJson(const UINT nID)
{
    const bool compress_mode = ( nID == ID_RUN_COMPRESS_JSON );

    ProcessorJson::FormatJson(*this, compress_mode);
}


void CodeView::OnUpdateRunFormatJson(CCmdUI* const pCmdUI)
{
    const LanguageSettings& view_language_settings = GetLanguageSettings();

    pCmdUI->Enable(view_language_settings.GetLexerLanguage() == SCLEX_JSON);
}


void CodeView::OnRunSpecFileDowngrade()
{
    ProcessorJson::DowngradeSpecFile(*this);
}


void CodeView::OnUpdateRunSpecFileDowngrade(CCmdUI* const pCmdUI)
{
    const std::optional<unsigned>& json_spec_file_index = GetLanguageSettings().GetJsonSpecFileIndex();
    ASSERT(json_spec_file_index.has_value());

    pCmdUI->Enable(( *json_spec_file_index == ID_RUN_CSPRO_SPEC_FILE_APP ||
                     *json_spec_file_index == ID_RUN_CSPRO_SPEC_FILE_DCF ));
}
