#pragma once

#include <zDesignerF/PropertiesDlgRunner.h>


// --------------------------------------------------------------------------
// WorkbenchPropertiesDlgRunner
// --------------------------------------------------------------------------

class WorkbenchPropertiesDlgRunner : public PropertiesDlgRunner
{
public:
    using PropertiesDlgRunner::PropertiesDlgRunner;

    bool AddApplicationPropertiesFilePage() const noexcept override { return false; }
};
