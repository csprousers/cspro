#pragma once

#include <engine/DeFld.h>
#include <zEngineO/Interpreter/InterpreterParadataDriver.h>

class CDataDict;
class CIntDriver;
class ItemIndex;
namespace Paradata { class Event; class FieldInfo; class FieldValueInfo;
                     class FieldValidationInfo; class NamedObject; }


enum class ParadataEngineEvent
{
    ApplicationStart,
    ApplicationStop,
    SessionStart,
    SessionStop,
    CaseStart,
    CaseStop
};


class EngineParadataDriver : public InterpreterParadataDriver // INTERPRETER_DLL_TODO move all to InterpreterParadataDriver
{
public:
    EngineParadataDriver(CIntDriver& interpreter);

    std::shared_ptr<Paradata::NamedObject> CreateObject(const Symbol& symbol);
    std::shared_ptr<Paradata::NamedObject> CreateObject(Paradata::NamedObject::Type type, std::string_view name_sv) override;

    std::unique_ptr<Paradata::FieldInfo> CreateFieldInfo(const VART* pVarT, const CNDIndexes& theIndex);
    std::unique_ptr<Paradata::FieldInfo> CreateFieldInfo(const VART* pVarT, const double* pdIndices);
    std::unique_ptr<Paradata::FieldInfo> CreateFieldInfo(const DEFLD3* pDeFld);
    std::unique_ptr<Paradata::FieldInfo> CreateFieldInfo(const VART* pVarT, const ItemIndex& item_index);

    std::unique_ptr<Paradata::FieldValueInfo> CreateFieldValueInfo(const VART* pVarT, const CNDIndexes& theIndex);
    std::unique_ptr<Paradata::FieldValidationInfo> CreateFieldValidationInfo(const VART* pVarT);

    void RegisterAndLogEvent(std::shared_ptr<Paradata::Event> event, const void* instance_object = nullptr) override;

    void LogEngineEvent(ParadataEngineEvent engine_event);

    void LogProperties();

    void ProcessCachedEvents(const std::vector<std::string>& event_strings);

private:
    const Logic::SymbolTable& GetSymbolTable() const;

    std::unique_ptr<Paradata::NamedObject> CreateObjectWorker(const Symbol& symbol);
    std::shared_ptr<Paradata::NamedObject> GetPrimaryFlowObject() override;

private:
    CIntDriver* const m_pIntDriver;
    CEngineDriver* const m_pEngineDriver;
};
