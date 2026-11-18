#pragma once

#include <zDesignerF/zDesignerF.h>
#include <zAppO/Application.h>


// --------------------------------------------------------------------------
// PropertiesDlgRunner provides a way, from zDesignerF, to access the
// PropertiesDlg object defined in the CSPro project. Eventually
// PropertiesDlg can be moved to zDesignerF.
// --------------------------------------------------------------------------

class CLASS_DECL_ZDESIGNERF PropertiesDlgRunner
{
public:
    PropertiesDlgRunner(const Application& application) noexcept;
    virtual ~PropertiesDlgRunner() noexcept = default;

    const Application& GetReferenceApplication() const noexcept { return m_referenceApplication; }

    void SetApplication(Application application) noexcept { m_application.emplace(std::move(application)); }

    // Shows the dialog, releasing the application if modified.
    std::optional<Application> ShowDialog();

    virtual bool AddApplicationPropertiesFilePage() const noexcept { return true; }

private:
    const Application& m_referenceApplication;
    std::optional<Application> m_application;
};
