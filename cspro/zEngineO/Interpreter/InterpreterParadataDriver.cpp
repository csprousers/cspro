#include "stdafx.h"
#include "IncludesRT.h"
#include "InterpreterParadataDriver.h"
#include <zMessageO/MessageManager.h>


InterpreterParadataDriver::InterpreterParadataDriver(LogicInterpreter& interpreter)
    :   m_interpreter(interpreter)
{
}


void InterpreterParadataDriver::ClearCachedObjects()
{
    m_cachedSymbolObjects.clear();
    m_cachedNonSymbolObjects.clear();
}


bool InterpreterParadataDriver::GetRecordIteratorLoadCases() const
{
    const Application* const application = m_interpreter.GetEngineData().application;

    return ( application != nullptr )
        ? application->GetApplicationProperties().GetParadataProperties().GetRecordIteratorLoadCases()
        : ReturnProgrammingError(false);
}


std::shared_ptr<Paradata::NamedObject> InterpreterParadataDriver::CreateObject(
    const Paradata::NamedObject::Type type,
    const std::string_view name_sv
)
{
    // there should not be be too many non-symbol objects so linearly search for a cached one
    const auto& lookup = std::find_if(
        m_cachedNonSymbolObjects.cbegin(), m_cachedNonSymbolObjects.cend(),
        [&](const std::shared_ptr<Paradata::NamedObject>& named_object)
        {
            return ( named_object->GetType() == type &&
                     named_object->GetName() == name_sv );
        }
    );

    if( lookup != m_cachedNonSymbolObjects.cend() )
        return *lookup;

    // if not found, add one
    return m_cachedNonSymbolObjects.emplace_back(
        std::make_unique<Paradata::NamedObject>(type,
            std::string(name_sv),
            GetPrimaryFlowObject())
    );
}


std::unique_ptr<Paradata::MessageEvent> InterpreterParadataDriver::CreateMessageEvent(
    const std::variant<MessageType, FunctionCode> message_type_or_function_code,
    int message_number,
    SharableString message_text
)
{
    Paradata::MessageEvent::Source source;
    MessageType message_type;
    SharableString unformatted_message_text;
    std::string message_language;

    if( std::holds_alternative<MessageType>(message_type_or_function_code) )
    {
        source = Paradata::MessageEvent::Source::System;
        message_type = std::get<MessageType>(message_type_or_function_code);
    }

    else
    {
        const FunctionCode& function_code = std::get<FunctionCode>(message_type_or_function_code);
        source =
            ( function_code == FNERRMSG_CODE )  ? Paradata::MessageEvent::Source::Errmsg :
            ( function_code == FNWARNING_CODE ) ? Paradata::MessageEvent::Source::Warning :
            ( function_code == FNDISPLAY_CODE ) ? Paradata::MessageEvent::Source::Display :
                                                  Paradata::MessageEvent::Source::Logtext;
        message_type = MessageType::User;
    }

    // process unnumbered messages
    if( message_type == MessageType::User )
    {
        const MessageManager& user_message_manager = m_interpreter.GetEngineData().GetUserMessageManager();
        const int message_number_for_display = user_message_manager.GetMessageNumberForDisplay(message_number);

        if( message_number != message_number_for_display )
        {
            unformatted_message_text = user_message_manager.GetUnnumberedMessageText(message_number);
            message_number = message_number_for_display;
        }
    }

    // for numbered messages, we need to look up the unformatted text and the language name
    if( !unformatted_message_text.IsSet() )
    {
        const MessageFile& message_file = ( source == Paradata::MessageEvent::Source::System )
            ? m_interpreter.GetEngineData().GetSystemMessageManager().GetMessageFile()
            : m_interpreter.GetEngineData().GetUserMessageManager().GetMessageFile();

        std::tie(unformatted_message_text, message_language) = message_file.GetMessageTextAndCurrentLanguage(message_number);
    }

    return std::make_unique<Paradata::MessageEvent>(
        source,
        message_type,
        message_number,
        std::move(message_text),
        std::move(unformatted_message_text),
        CreateObject(Paradata::NamedObject::Type::Language, message_language)
    );
}


void InterpreterParadataDriver::RegisterAndLogEvent(std::shared_ptr<Paradata::Event> event, const void* const instance_object/* = nullptr*/)
{
    ASSERT(event != nullptr);

    Paradata::Logger::LogEvent(std::move(event), instance_object);
}
