#pragma once

#include <zEngineO/zEngineO.h>
#include <zParadataO/ParadataDriver.h>

class LogicInterpreter;


class ZENGINEO_API InterpreterParadataDriver : public Paradata::ParadataDriver
{
public:
    InterpreterParadataDriver(LogicInterpreter& interpreter);

    void ClearCachedObjects();

    bool GetRecordIteratorLoadCases() const override;

    std::shared_ptr<Paradata::NamedObject> CreateObject(Paradata::NamedObject::Type type, std::string_view name_sv) override;

    std::unique_ptr<Paradata::MessageEvent> CreateMessageEvent(std::variant<MessageType, FunctionCode> message_type_or_function_code,
                                                               int message_number, SharableString message_text) override;

    void RegisterAndLogEvent(std::shared_ptr<Paradata::Event> event, const void* instance_object = nullptr) override;

protected:
    virtual std::shared_ptr<Paradata::NamedObject> GetPrimaryFlowObject() { return nullptr; } // INTERPRETER_DLL_TODO perhaps no longer virtual?

private:
    LogicInterpreter& m_interpreter;

protected: // INTERPRETER_DLL_TODO make private once EngineParadataDriver no longer exists
    std::vector<std::shared_ptr<Paradata::NamedObject>> m_cachedSymbolObjects;
    std::vector<std::shared_ptr<Paradata::NamedObject>> m_cachedNonSymbolObjects;
};
