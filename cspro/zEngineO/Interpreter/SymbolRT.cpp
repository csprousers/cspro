#include "stdafx.h"
#include "IncludesRT.h"
#include "AllSymbols.h"
#include <engine/FrequencyDriver.h>


Engine::Value LogicInterpreter::ResetSymbol(Symbol& symbol, const int initialize_value/* = -1*/)
{
    const bool has_initialize_value = ( initialize_value >= 0 );

    // if there is no initialize value, we can simply reset most symbols
    if( !has_initialize_value && !symbol.IsOneOf(SymbolType::NamedFrequency,
                                                 SymbolType::Variable) )
    {
        symbol.Reset();

        return Engine::Value::Undefined<double>();
    }

    // if there is an initialize value, we can simply execute the node for most symbols
    if( has_initialize_value && !symbol.IsOneOf(SymbolType::Array,
                                                SymbolType::NamedFrequency,
                                                SymbolType::Variable,
                                                SymbolType::WorkString,
                                                SymbolType::WorkVariable) )
    {
        ASSERT(!symbol.IsA(SymbolType::Dictionary));

        return ExecuteInstruction(initialize_value);
    }


    // special processing for arrays
    if( symbol.IsA(SymbolType::Array) )
    {
        ASSERT(has_initialize_value);

        LogicArray& logic_array = assert_cast<LogicArray&>(symbol);
        logic_array.Reset();

        const Nodes::List* array_values = &GetListNode(initialize_value);
        std::unique_ptr<int[]> pre80_array_values_node;

        if( m_engineData->PredatesCompiledLogicVersion(Serializer::Iteration_8_0_000_1) )
        {
            const int* const old_node = reinterpret_cast<const int*>(array_values);
            const int repeat_values = old_node[0];
            const int number_values = old_node[1];
            pre80_array_values_node = std::make_unique_for_overwrite<int[]>(number_values + 2);
            pre80_array_values_node[0] = number_values + 1;
            pre80_array_values_node[1] = repeat_values;
            memcpy(pre80_array_values_node.get() + 2, old_node + 2, number_values * sizeof(int));
            array_values = reinterpret_cast<const Nodes::List*>(pre80_array_values_node.get());
        }

        ASSERT(array_values->number_elements >= 2);

        const bool repeat_values = ( array_values->elements[0] == 1 );

        if( logic_array.IsNumeric() )
        {
            std::vector<double> initial_values;

            for( int i = 1; i < array_values->number_elements; ++i )
                initial_values.emplace_back(Evaluate<double>(array_values->elements[i]));

            logic_array.SetInitialValues(std::move(initial_values), repeat_values);
        }

        else
        {
            std::vector<SharableString> initial_values;

            for( int i = 1; i < array_values->number_elements; ++i )
                initial_values.emplace_back(Evaluate<SharableString>(array_values->elements[i]));

            logic_array.SetInitialValues(std::move(initial_values), repeat_values);
        }

        return Engine::Value::Undefined<double>();
    }


    // special processing for named frequencies
    if( symbol.IsA(SymbolType::NamedFrequency) )
    {
        const NamedFrequency& named_frequency = assert_cast<const NamedFrequency&>(symbol);

        GetFrequencyDriver_INTERPRETER_DLL_TODO()->ResetFrequency(named_frequency.GetFrequencyIndex(), initialize_value);

        return Engine::Value::Undefined<double>();
    }


    // special processing for variables
    if( symbol.IsA(SymbolType::Variable) )
    {
        ASSERT82(false); // temporary string / alpha variables should all be WorkString symbols now

        SharableString value = ( initialize_value >= 0 )
            ? Evaluate<SharableString>(initialize_value)
            : SharableString();

        AssignValueToVART_INTERPRETER_DLL_TODO(
            assert_cast<VART&>(symbol),
            0, // zero_based_occurrence
            value
        );

        return value;
    }


    // special processing for work strings
    if( symbol.IsA(SymbolType::WorkString) )
    {
        ASSERT(has_initialize_value);
        WorkString& work_string = assert_cast<WorkString&>(symbol);
        work_string.SetString(Evaluate<SharableString>(initialize_value));
        return work_string.GetSharableString();
    }


    if( symbol.IsA(SymbolType::WorkVariable) )
    {
        ASSERT(has_initialize_value);
        WorkVariable& work_variable = assert_cast<WorkVariable&>(symbol);
        work_variable.SetValue(Evaluate<double>(initialize_value));
        return work_variable.GetValue();
    }


    ASSERT(false);
    return Engine::Value::Undefined<double>();
}


Engine::Value LogicInterpreter::ex_Symbol_reset(const int program_index)
{
    // this function should reset any locally declared symbols to their default values
    const auto& symbol_reset_node = GetNode<Nodes::SymbolReset>(program_index);

    return ResetSymbol(NPT_Ref(symbol_reset_node.symbol_index), symbol_reset_node.initialize_value);
}


Engine::Value LogicInterpreter::ex_Symbol_getLabel(const int program_index)
{
    const auto& symbol_va_with_subscript_node = GetNode<Nodes::SymbolVariableArgumentsWithSubscript>(program_index);
    const SharableString language = EvaluateNullableSharableString(symbol_va_with_subscript_node.arguments[0]);
    const Symbol& symbol = GetFromSymbolOrEngineItemForStaticFunction(symbol_va_with_subscript_node.symbol_index, symbol_va_with_subscript_node.subscript_compilation);

    // if no language is defined, or it is blank, we can return the label directly
    if( !language.IsSet() || language->empty() )
        return SymbolCalculator::GetLabel(symbol);

    // otherwise we have to look for the label in the dictionary, which is
    // currently the only location where labels can have multiple languages
    const EngineItemAccessor* const engine_item_accessor = symbol.GetEngineItemAccessor();

    if( engine_item_accessor != nullptr )
    {
        const CDictItem& dict_item = engine_item_accessor->GetDictItem();
        const std::optional<size_t> language_index = dict_item.GetRecord()->GetDataDict()->IsLanguageDefined(*language);

        if( language_index.has_value() )
            return UTF8_TODO::GetUtf8(dict_item.GetLabelSet().GetLabel(*language_index, false));
    }

    return Engine::Value::Undefined<SharableString>();
}


Engine::Value LogicInterpreter::ex_Symbol_getName(const int program_index)
{
    const auto& symbol_va_with_subscript_node = GetNode<Nodes::SymbolVariableArgumentsWithSubscript>(program_index);
    const Symbol& symbol = GetFromSymbolOrEngineItemForStaticFunction(symbol_va_with_subscript_node.symbol_index, symbol_va_with_subscript_node.subscript_compilation);

    return symbol.GetName();
}
