#include "StdAfx.h"
#include "WorkbenchApplicationLoader.h"
#include <zMessageO/SystemMessages.h>


WorkbenchApplicationLoader::WorkbenchApplicationLoader(
    WorkbenchData& data,
    std::shared_ptr<const std::vector<std::shared_ptr<CDataDict>>> dictionaries,
    AppMessageFile app_message_file,
    std::shared_ptr<TextSource> logic_text_source,
    std::unique_ptr<CodeFile> js_code_file
) noexcept
    :   m_data(data),
        m_dictionaries(std::move(dictionaries)),
        m_appMessageFile(std::move(app_message_file)),
        m_logicTextSource(std::move(logic_text_source)),
        m_jsCodeFile(std::move(js_code_file))
{
    ASSERT(m_appMessageFile.GetSharedTextSource() != nullptr);

    ASSERT(m_logicTextSource != nullptr || m_jsCodeFile != nullptr);

    ASSERT(m_jsCodeFile == nullptr || ( m_jsCodeFile->GetSharedTextSource() != nullptr &&
                                        m_jsCodeFile->GetCodeType() == CodeType::JavaScriptGlobal ));
}


bool WorkbenchApplicationLoader::HasErrors() const
{
    const auto& lookup = std::find_if(
        m_parserMessages.cbegin(), m_parserMessages.cend(),
        [](const Logic::ParserMessage& parser_message) { return ( parser_message.type == Logic::ParserMessage::Type::Error ); }
    );

    return ( lookup != m_parserMessages.cend() );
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
    if( m_data.engine_data->system_message_manager == nullptr )
    {
        m_data.engine_data->system_message_manager = std::make_unique<MessageManager>(
            SystemMessages::GetSharedMessageFile()
        );
    }

    return m_data.engine_data->system_message_manager;
}


std::shared_ptr<MessageManager> WorkbenchApplicationLoader::GetUserMessages()
{
    ASSERT(m_appMessageFile.GetType() == AppMessageFile::Type::User);

    // only compile the messages when changed
    const int64_t iteration_messages = m_appMessageFile.GetTextSource().GetModifiedIteration();

    if( iteration_messages != m_data.compiled_iteration_messages )
    {
        m_data.user_message_manager = std::make_unique<MessageManager>();

        m_data.user_message_manager->Load(
            m_appMessageFile.GetTextSource(),
            m_data.application->GetLogicSettings().GetVersion()
        );

        m_data.compiled_iteration_messages = iteration_messages;
    }

    ASSERT(m_data.user_message_manager != nullptr);

    return m_data.user_message_manager;
}
