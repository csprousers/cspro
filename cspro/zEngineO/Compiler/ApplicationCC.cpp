#include "stdafx.h"
#include "IncludesCC.h"
#include "EngineDictionaryFactory.h"


void LogicCompiler::AddApplicationObjects()
{
    ASSERT(m_engineData->application != nullptr);

    // for now this is only used for scripts
    ASSERT(GetEngineAppType() == EngineAppType::Script);

    ASSERT(m_symbolTable.GetTableSize() == Logic::SymbolTable::FirstValidSymbolIndex);

    // add external dictionaries
    for( const std::shared_ptr<CDataDict>& dictionary : m_engineData->application->GetRuntimeExternalDictionaries() )
    {
        const DictionaryType dictionary_type = m_engineData->application->GetDictionaryType(*dictionary);
        ASSERT(dictionary_type == DictionaryType::External);

        // make sure that there isn't a dictionary with the same name already inserted
        if( m_symbolTable.NameExists(dictionary->GetName()) )
            IssueError(MGF::dictionary_name_not_unique_10057, ToString(dictionary_type), dictionary->GetName().c_str());

        const std::shared_ptr<EngineDictionary> engine_dictionary = EngineDictionaryFactory::CreateDictionary(dictionary, *m_engineData);
        m_engineData->AddSymbol(engine_dictionary);

        for( const std::string& alias : dictionary->GetAliases() )
            m_symbolTable.AddAlias(alias, *engine_dictionary);
    }
}
