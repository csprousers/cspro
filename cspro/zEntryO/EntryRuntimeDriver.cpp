#include "StdAfx.h"
#include "EntryRuntimeDriver.h"


EntryRuntimeDriver::EntryRuntimeDriver(CEntryDriver& entry_driver) noexcept
    :   m_entryDriver(entry_driver),
        m_pEntryDriver(&m_entryDriver)
{
}
