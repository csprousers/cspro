#include "stdafx.h"
#include "IncludesRT.h"


void LogicInterpreter::OpenListingFile()
{
    // this implementation is now only used by CIntDriver,
    // and the lister is opened independently of CIntDriver
    ASSERT(m_engineData->lister != nullptr || GetEngineAppType() == EngineAppType::Entry);
}


void LogicInterpreter::CloseListingFile()
{
    // this implementation is now only used by CIntDriver,
    // and the lister is opened independently of CIntDriver
    ASSERT(m_engineData->lister != nullptr || GetEngineAppType() == EngineAppType::Entry);
}
