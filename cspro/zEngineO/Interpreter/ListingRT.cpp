#include "stdafx.h"
#include "IncludesRT.h"
#include <zListingO/ListerWriteFile.h>
#include <zListingO/TextWriteFile.h>


void LogicInterpreter::OpenListingFile()
{
    // this implementation is now only used by CIntDriver,
    // and the lister is opened independently of CIntDriver
    ASSERT(m_engineData->lister != nullptr || GetEngineAppType() == EngineAppType::Entry);
}


void LogicInterpreter::CloseListingFile()
{
    // this implementation is now only used by CIntDriver,
    // and the lister is opened independently of CIntDriver
    ASSERT(m_engineData->lister != nullptr || GetEngineAppType() == EngineAppType::Entry);
}


std::unique_ptr<Listing::WriteFile> LogicInterpreter::OpenWriteFile()
{
    ASSERT(m_writeFile == nullptr);

    if( m_engineData->pff != nullptr && !m_engineData->pff->GetWriteFName().IsEmpty() )
    {
        return std::make_unique<Listing::TextWriteFile>(UTF8_TODO::GetUtf8(m_engineData->pff->GetWriteFName()));
    }

    else if( m_engineData->lister != nullptr )
    {
        return std::make_unique<Listing::ListerWriteFile>(m_engineData->lister);
    }

    return nullptr;
}


void LogicInterpreter::CloseWriteFile() noexcept
{
    // make sure that the lister outlives the write file
    ASSERT(dynamic_cast<Listing::ListerWriteFile*>(m_writeFile.get()) == nullptr ||
           m_engineData->lister != nullptr);

    m_writeFile.reset();
}


Engine::Value LogicInterpreter::ex_write(const int program_index)
{
    if( m_writeFile == nullptr )
        return Engine::Value::Bool(false);

    m_writeFile->WriteLine(EvaluateUserMessage(program_index, FunctionCode::FNWRITE_CODE));

    return Engine::Value::Bool(true);
}
