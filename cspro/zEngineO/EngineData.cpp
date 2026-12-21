#include "stdafx.h"
#include "EngineData.h"
#include "AllSymbols.h"
#include "JavaScriptProcessor.h"
#include <engine/Ctab.h>
#include <zUtilO/CommonStore.h>
#include <zMessageO/ExceptionThrowingSystemMessageIssuer.h>
#include <zMessageO/MessageEvaluator.h>
#include <zMessageO/MessageManager.h>
#include <zMessageO/SystemMessageFormatter.h>


EngineData::EngineData(std::shared_ptr<EngineAccessor> engine_accessor_)
    :   engine_accessor(std::move(engine_accessor_)),
        application(nullptr),
        runtime_events_processor(*this),
        compiled_logic_version(Serializer::GetCurrentVersion())
{
    ASSERT(engine_accessor != nullptr);
}


EngineData::~EngineData()
{
    Clear();
}


int EngineData::AddSymbol(std::shared_ptr<Symbol> symbol, const Logic::SymbolTable::NameMapAddition name_map_addition/* = Logic::SymbolTable::NameMapAddition::ToCurrentScope*/)
{
    ASSERT(symbol != nullptr);

    // add the symbol to the symbol table
    symbol_table.AddSymbol(symbol, name_map_addition);

    // some symbols are also stored in container-based tables
    auto add_symbol_to_container = [&](auto& objects, auto* object)
    {
        object->SetContainerIndex(int32_cast(objects.size()));
        objects.emplace_back(object);
    };

    switch( symbol->GetType() )
    {
        case SymbolType::Array:
        {
            arrays.emplace_back(assert_cast<LogicArray*>(symbol.get()));
            break;
        }

        case SymbolType::Dictionary:
        {
            engine_dictionaries.emplace_back(assert_cast<EngineDictionary*>(symbol.get()));
            break;
        }

        case SymbolType::File:
        {
            LogicFile& logic_file = assert_cast<LogicFile&>(*symbol);

            if( logic_file.HasGlobalVisibility() )
                files_global_visibility.emplace_back(&logic_file);

            break;
        }

        case SymbolType::Flow:
        {
            flows.emplace_back(assert_cast<Flow*>(symbol.get()));
            break;
        }

        case SymbolType::Pre80Flow:
        {
            flows_pre80.emplace_back(assert_cast<FLOW*>(symbol.get()));
            break;
        }

        case SymbolType::ValueSet:
        {
            ValueSet& value_set = assert_cast<ValueSet&>(*symbol);

            if( !value_set.IsDynamic() )
                value_sets_not_dynamic.emplace_back(&value_set);

            break;
        }

        // contained-based tables...
        case SymbolType::Crosstab:
        {
#ifdef WIN_DESKTOP
            add_symbol_to_container(crosstabs, assert_cast<CTAB*>(symbol.get()));
#endif
            break;
        }

        case SymbolType::Pre80Dictionary:
        {
            add_symbol_to_container(dictionaries_pre80, assert_cast<DICT*>(symbol.get()));
            break;
        }

        case SymbolType::Group:
        {
            add_symbol_to_container(groups, assert_cast<GROUPT*>(symbol.get()));
            break;
        }

        case SymbolType::Section:
        {
            add_symbol_to_container(sections, assert_cast<SECT*>(symbol.get()));
            break;
        }

        case SymbolType::Variable:
        {
            add_symbol_to_container(variables, assert_cast<VART*>(symbol.get()));
            break;
        }
    }

    return symbol->GetSymbolIndex();
}


void EngineData::Clear()
{
    numeric_constants.clear();
    string_literals.clear();

    frequencies.clear();
    imputations.clear();

    for( std::shared_ptr<std::unique_ptr<SymbolReference<std::shared_ptr<Symbol>>>>& evaluated_symbol_reference : evaluated_symbol_references )
    {
        ASSERT(evaluated_symbol_reference != nullptr && *evaluated_symbol_reference != nullptr);
        (*evaluated_symbol_reference).reset();
    }

    evaluated_symbol_references.clear();

    symbol_table.Clear();

    arrays.clear();
    engine_dictionaries.clear();
    files_global_visibility.clear();
    flows.clear();
    flows_pre80.clear();
    value_sets_not_dynamic.clear();

    crosstabs.clear();
    dictionaries_pre80.clear();
    groups.clear();
    sections.clear();
    variables.clear();

    question_text_string_writer.reset();
}


void EngineData::ClearForRuntimeReuse()
{
    Clear();

    runtime_driver.reset();

    system_message_manager.reset();
    user_message_manager.reset();
    user_message_evaluator.reset();

    lister.reset();

    ASSERT(!runtime_events_processor.HasEvents());

    logic_byte_code.Clear();

    if( javascript_processor != nullptr )
        javascript_processor->Reset();
}


const std::shared_ptr<CommonStore>& EngineData::GetCommonStore()
{
    if( common_store == nullptr )
    {
        auto new_common_store = std::make_unique<CommonStore>();

        std::string common_store_file_path = ( pff != nullptr ) ? UTF8_TODO::GetUtf8(pff->GetCommonStoreFName()) :
                                                                  std::string();

        if( new_common_store->Open({ CommonStore::TableType::UserSettings, CommonStore::TableType::PersistentVariables },
                                   std::move(common_store_file_path)) )
        {
            common_store = std::move(new_common_store);
        }
    }

    return common_store;
}


SystemMessageFormatter& EngineData::GetSystemMessageFormatter()
{
    if( system_message_formatter == nullptr )
        system_message_formatter = std::make_unique<SystemMessageFormatter>();

    return *system_message_formatter;
}


SystemMessageIssuer& EngineData::GetSystemMessageIssuer()
{
    if( system_message_issuer == nullptr )
    {
        ASSERT(false);
        system_message_issuer = std::make_unique<ExceptionThrowingSystemMessageIssuer>();
    }

    return *system_message_issuer;
}


std::shared_ptr<SystemMessageIssuer> EngineData::GetSharedSystemMessageIssuer()
{
    GetSystemMessageIssuer();
    return system_message_issuer;
}


MessageManager& EngineData::GetSystemMessageManager()
{
    if( system_message_manager == nullptr )
    {
        ASSERT(false);
        system_message_manager = std::make_unique<MessageManager>();
    }

    return *system_message_manager;
}


MessageManager& EngineData::GetUserMessageManager()
{
    if( user_message_manager == nullptr )
    {
        ASSERT(false);
        user_message_manager = std::make_unique<MessageManager>();
    }

    return *user_message_manager;
}


MessageEvaluator& EngineData::GetUserMessageEvaluator()
{
    if( user_message_evaluator == nullptr )
    {
        user_message_evaluator = std::make_unique<MessageEvaluator>(
            GetUserMessageManager().GetSharedMessageFile()
        );
    }

    return *user_message_evaluator;
}


EngineJavaScriptProcessor& EngineData::GetJavaScriptProcessor()
{
    if( javascript_processor == nullptr )
        javascript_processor = std::make_unique<EngineJavaScriptProcessor>(*this);

    return *javascript_processor;
}
