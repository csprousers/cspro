#include "StdAfx.h"
#include "WorkbenchApplicationLoader.h"
#include <zMessageO/SystemMessages.h>


WorkbenchApplicationLoader::WorkbenchApplicationLoader(
    WorkbenchData& data,
    std::shared_ptr<const std::vector<std::shared_ptr<CDataDict>>> dictionaries,
    std::shared_ptr<const TextSourceEditable> messages_text_source
) noexcept
    :   m_data(data),
        m_dictionaries(std::move(dictionaries)),
        m_messagesTextSource(std::move(messages_text_source))
{
    ASSERT(m_messagesTextSource != nullptr);
}


Application* WorkbenchApplicationLoader::GetApplication()
{
    return m_data.application.get();
}


std::shared_ptr<CDataDict> WorkbenchApplicationLoader::GetDictionary(const std::string& dictionary_file_path)
{
    if( m_dictionaries != nullptr )
    {
        const auto& lookup = std::find_if(
            m_dictionaries->cbegin(), m_dictionaries->cend(),
            [&](const std::shared_ptr<CDataDict>& dictionary) { return SO::EqualsNoCase(dictionary_file_path, dictionary->GetFilePath()); }
        );

        if( lookup != m_dictionaries->cend() )
            return *lookup;
    }

    throw ProgrammingErrorException();
}


std::shared_ptr<CDEFormFile> WorkbenchApplicationLoader::GetFormFile(const std::string& /*form_file_path*/)
{
    throw ProgrammingErrorException();
}


std::shared_ptr<CTabSet> WorkbenchApplicationLoader::GetTableSpec(const std::string& /*table_spec_file_path*/)
{
    throw ProgrammingErrorException();
}


std::shared_ptr<MessageManager> WorkbenchApplicationLoader::GetSystemMessages()
{
    // the user cannot specify any messages as system messages for a workbench script,
    // so load the default system messages
    if( m_data.system_message_manager == nullptr )
    {
        m_data.system_message_manager = std::make_unique<MessageManager>(
            SystemMessages::GetSharedMessageFile()
        );
    }

    return m_data.system_message_manager;
}


std::shared_ptr<MessageManager> WorkbenchApplicationLoader::GetUserMessages()
{
    // only compile the messages when changed
    const int64_t iteration_messages = m_messagesTextSource->GetModifiedIteration();

    if( iteration_messages != m_data.compiled_iteration_messages )
    {
        m_data.user_message_manager = std::make_unique<MessageManager>();

        m_data.user_message_manager->Load(
            *m_messagesTextSource,
            m_data.application->GetLogicSettings().GetVersion()
        );

        m_data.compiled_iteration_messages = iteration_messages;
    }

    ASSERT(m_data.user_message_manager != nullptr);

    return m_data.user_message_manager;
}
