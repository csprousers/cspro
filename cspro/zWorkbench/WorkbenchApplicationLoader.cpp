#include "StdAfx.h"
#include "WorkbenchApplicationLoader.h"


WorkbenchApplicationLoader::WorkbenchApplicationLoader(WorkbenchData& data) noexcept
    :   m_data(data)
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


std::shared_ptr<MessageManager> WorkbenchApplicationLoader::GetSystemMessages() // WB_TODO
{
    throw ProgrammingErrorException();
}


std::shared_ptr<MessageManager> WorkbenchApplicationLoader::GetUserMessages() // WB_TODO
{
    throw ProgrammingErrorException();
}
