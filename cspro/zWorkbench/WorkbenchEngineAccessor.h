#pragma once

#include <zEngineO/EngineAccessor.h>


class WorkbenchEngineAccessor : public EngineAccessor
{
public:
    void ea_SetVarTValueSetter(std::function<void(Symbol* pVarT, std::wstring)> setter) override;
    void ea_SetVarTValue(Symbol* symbol, std::wstring value) override;
    std::shared_ptr<SystemMessageIssuer> ea_GetSharedSystemMessageIssuer() override;
    std::set<int>& ea_GetPersistentSymbolsNeedingResetSet() override;
    Listing::Lister* ea_GetLister() override;

private:
    static CSProException CreateUnimplementedException(const char* missing_method);
};
