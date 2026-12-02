#include "StdAfx.h"
#include "EntryRuntimeDriver.h"
#include <zEngineO/EngineValue.h>


EntryRuntimeDriver::EntryRuntimeDriver(CEntryDriver& entry_driver) noexcept
    :   m_entryDriver(entry_driver),
        m_pEntryDriver(&m_entryDriver)
{
}


Engine::Value EntryRuntimeDriver::GetOperatorId()
{
    return UTF8_TODO::GetUtf8(m_entryDriver.GetOperatorId());
}


bool EntryRuntimeDriver::SetOperatorId(SharableString operator_id)
{
    m_entryDriver.SetOperatorId(UTF8_TODO::GetCString(std::move(operator_id)));
    return true;
}
