#pragma once

#include <zEngineO/RuntimeDriver.h>
#include <engine/Entdrv.h>


class EntryRuntimeDriver : public RuntimeDriver
{
public:
    EntryRuntimeDriver(CEntryDriver& entry_driver) noexcept;

    Engine::Value GetOperatorId() override;
    bool SetOperatorId(SharableString operator_id) override;

private:
    CEntryDriver& m_entryDriver;
    CEntryDriver* m_pEntryDriver;
};
