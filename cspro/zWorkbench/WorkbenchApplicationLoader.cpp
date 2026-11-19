#include "StdAfx.h"
#include "WorkbenchApplicationLoader.h"
#include <zMessageO/SystemMessages.h>


WorkbenchApplicationLoader::WorkbenchApplicationLoader(WorkbenchData& data) noexcept
    :   m_data(data),
        m_hasErrors(false)
{
}


Application* WorkbenchApplicationLoader::GetApplication()
{
    return m_data.application.get();
}


std::shared_ptr<CDataDict> WorkbenchApplicationLoader::GetDictionary(const std::string& dictionary_file_path)
{
    if( m_data.dictionaries != nullptr )
    {
        const auto& lookup = std::find_if(
            m_data.dictionaries->cbegin(), m_data.dictionaries->cend(),
            [&](const std::shared_ptr<CDataDict>& dictionary) { return SO::EqualsNoCase(dictionary_file_path, dictionary->GetFilePath()); }
        );

        if( lookup != m_data.dictionaries->cend() )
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
    // so long the default system messages
    SystemMessages::LoadMessages(
        { }, // application_file_path,
        { } // additional_message_text_sources
    );

    return std::make_unique<MessageManager>(SystemMessages::GetSharedMessageFile());
}


std::shared_ptr<MessageManager> WorkbenchApplicationLoader::GetUserMessages()
{
    ASSERT(m_data.messages_text_source != nullptr);

    // only compile the messages when changed
    if( m_data.cached_user_message_manager.has_value() &&
        std::get<0>(*m_data.cached_user_message_manager) == m_data.messages_text_source->GetModifiedIteration() )
    {
        return std::get<1>(*m_data.cached_user_message_manager);
    }

    auto user_message_manager = std::make_shared<MessageManager>();

    user_message_manager->Load(
        *m_data.messages_text_source,
        m_data.application->GetLogicSettings().GetVersion()
    );

    // cache the compiled messages
    m_data.cached_user_message_manager.emplace(
        m_data.messages_text_source->GetModifiedIteration(),
        user_message_manager
    );

    return user_message_manager;
}
