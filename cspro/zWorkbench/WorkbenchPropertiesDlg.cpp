#include "StdAfx.h"
#include "WorkbenchPropertiesDlg.h"
#include <zUtilO/DataExchange.h>


// --------------------------------------------------------------------------
// WorkbenchPropertiesDlgRunner
// --------------------------------------------------------------------------

WorkbenchPropertiesDlgRunner::WorkbenchPropertiesDlgRunner(const WorkbenchProperties& workbench_properties)
    :   PropertiesDlgRunner(workbench_properties.GetApplication()),
        m_workbenchProperties(workbench_properties)
{
}


void WorkbenchPropertiesDlgRunner::AddCustomPages(const AddCustomPagesCallback& add_page_callback)
{
    auto workbench_properties_dlg = std::make_shared<WorkbenchPropertiesDlg>(*this);

    add_page_callback(
        L"Logic Workbench",
        workbench_properties_dlg.get(),
        IDD_WORKBENCH_PROPERTIES,
        workbench_properties_dlg
    );
}


std::tuple<std::optional<Application>, std::optional<WBProperties>> WorkbenchPropertiesDlgRunner::ShowDialog()
{
    std::optional<Application> modified_application = __super::ShowDialog();

    // if the workbench-specific properties did not change, reset the object before returning it
    if( *m_dialogWbProperties == m_workbenchProperties.GetWBProperties() )
        m_dialogWbProperties.reset();

    return std::make_tuple(std::move(modified_application), std::move(m_dialogWbProperties));
}



// --------------------------------------------------------------------------
// WorkbenchPropertiesDlg
// --------------------------------------------------------------------------

WorkbenchPropertiesDlg::WorkbenchPropertiesDlg(WorkbenchPropertiesDlgRunner& wb_dlg_runner, CWnd* const pParent/* = nullptr*/)
    :   CDialog(IDD_WORKBENCH_PROPERTIES, pParent),
        m_wbDlgRunner(wb_dlg_runner),
        m_errmsgModeRadioEnumHelper({ WBProperties::ErrmsgMode::Log,
                                      WBProperties::ErrmsgMode::Display,
                                      WBProperties::ErrmsgMode::Both }),
        m_displayLastResultRadioEnumHelper({ WBProperties::DisplayLastResult::Always,
                                             WBProperties::DisplayLastResult::WhenNotUndefined,
                                             WBProperties::DisplayLastResult::Never})
{
    PropertiesToForm(m_wbDlgRunner.m_workbenchProperties.GetWBProperties());
}


void WorkbenchPropertiesDlg::DoDataExchange(CDataExchange* const pDX)
{
    CDialog::DoDataExchange(pDX);

    DDX_Check(pDX, IDC_AUTO_ADD_OPEN_DICTS, m_wbDlgRunner.m_dialogWbProperties->add_open_dictionaries);
    DDX_Check(pDX, IDC_EVALUATE_JAVASCRIPT_WITH_LOGIC, m_wbDlgRunner.m_dialogWbProperties->evaluate_js_with_logic);
    DDX_CBIndex(pDX, IDC_ERRMSG_RESULT, m_errmsgModeRadioEnumHelper, m_wbDlgRunner.m_dialogWbProperties->errmsg_mode);
    DDX_CBIndex(pDX, IDC_DISPLAY_LAST_RESULT, m_displayLastResultRadioEnumHelper, m_wbDlgRunner.m_dialogWbProperties->display_last_result);
    DDX_Check(pDX, IDC_DISPLAY_MESSAGE_SOURCES, m_wbDlgRunner.m_dialogWbProperties->display_message_sources);
}


void WorkbenchPropertiesDlg::PropertiesToForm(const WBProperties& wb_properties)
{
    m_wbDlgRunner.m_dialogWbProperties.emplace(wb_properties);
}


void WorkbenchPropertiesDlg::FormToProperties()
{
    UpdateData(TRUE);
}


void WorkbenchPropertiesDlg::ResetProperties()
{
    const WBProperties default_wb_properties;

    PropertiesToForm(default_wb_properties);

    UpdateData(FALSE);
}


void WorkbenchPropertiesDlg::OnOK()
{
    FormToProperties();

    CDialog::OnOK();
}
