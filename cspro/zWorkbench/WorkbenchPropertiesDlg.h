#pragma once

#include <zDesignerF/PropertiesDlgRunner.h>
#include <CSPro/PropertiesDlgPage.h>


// --------------------------------------------------------------------------
// WorkbenchPropertiesDlgRunner
// --------------------------------------------------------------------------

class WorkbenchPropertiesDlgRunner : public PropertiesDlgRunner
{
    friend class WorkbenchPropertiesDlg;

public:
    WorkbenchPropertiesDlgRunner(const WorkbenchProperties& workbench_properties);

    std::tuple<std::optional<Application>, std::optional<WBProperties>> ShowDialog();

protected:
    bool AddApplicationPropertiesFilePage() const noexcept override { return false; }

    void AddCustomPages(const AddCustomPagesCallback& add_page_callback) override;

private:
    const WorkbenchProperties& m_workbenchProperties;
    std::optional<WBProperties> m_dialogWbProperties;
};


// --------------------------------------------------------------------------
// WorkbenchPropertiesDlg
// --------------------------------------------------------------------------

class WorkbenchPropertiesDlg : public CDialog, public PropertiesDlgPage
{
public:
    WorkbenchPropertiesDlg(WorkbenchPropertiesDlgRunner& wb_dlg_runner, CWnd* pParent = nullptr);

    void FormToProperties() override;
    void ResetProperties() override;

protected:
    void DoDataExchange(CDataExchange* pDX) override;

    void OnOK() override;

private:
    void PropertiesToForm(const WBProperties& wb_properties);

private:
    WorkbenchPropertiesDlgRunner& m_wbDlgRunner;
    RadioEnumHelper<WBProperties::ErrmsgMode> m_errmsgModeRadioEnumHelper;
    RadioEnumHelper<WBProperties::DisplayLastResult> m_displayLastResultRadioEnumHelper;
};
