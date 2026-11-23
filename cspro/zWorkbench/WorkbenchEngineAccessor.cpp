#include "StdAfx.h"
#include "WorkbenchEngineAccessor.h"


CSProException WorkbenchEngineAccessor::CreateUnimplementedException(const char* const missing_method)
{
    return CSProException("There was an error running the engine. CSPro currently supports the dynamic execution "
                          "of only some logic statements and functions. Missing method: %s",
                          ( missing_method != nullptr ) ? missing_method : ReturnProgrammingError("<unknown>"));
}


void WorkbenchEngineAccessor::ea_SetVarTValueSetter(std::function<void(Symbol* pVarT, std::wstring)> /*setter*/)
{
    ASSERT(false);
    throw CreateUnimplementedException("ea_SetVarTValueSetter");
}


void WorkbenchEngineAccessor::ea_SetVarTValue(Symbol* /*symbol*/, std::wstring /*value*/)
{
    ASSERT(false);
    throw CreateUnimplementedException("ea_SetVarTValue");
}


std::shared_ptr<SystemMessageIssuer> WorkbenchEngineAccessor::ea_GetSharedSystemMessageIssuer()
{
    throw CreateUnimplementedException("ea_GetSharedSystemMessageIssuer");
}


std::set<int>& WorkbenchEngineAccessor::ea_GetPersistentSymbolsNeedingResetSet()
{
    ASSERT(false);
    throw CreateUnimplementedException("ea_GetPersistentSymbolsNeedingResetSet");
}


Listing::Lister* WorkbenchEngineAccessor::ea_GetLister()
{
    throw CreateUnimplementedException("ea_GetLister");
}
