#include "stdafx.h"
#include "IncludesRT.h"
#include "UserFunction.h"
#include <zLogicO/SpecialFunction.h>


Engine::Value LogicInterpreter::ex_UserFunction_compute(const int program_index)
{
    const auto& symbol_compute_expression_node = GetNode<Nodes::SymbolComputeExpression>(program_index);
    const auto& symbol_value_node = GetNode<Nodes::SymbolValue>(symbol_compute_expression_node.symbol_value_node_index);
    ASSERT(symbol_value_node.symbol_compilation == -1);

    UserFunction& user_function = GetSymbolUserFunction(symbol_value_node.symbol_index);

    // string assignments are handled in ex_string_compute
    ASSERT(IsNumeric(user_function.GetReturnDataType()));

    const double value = Evaluate<double>(symbol_compute_expression_node.rhs_expression);

    user_function.SetReturnValue(value);

    return value;
}


bool LogicInterpreter::HasSpecialFunction(const SpecialFunction::Code special_function)
{
    return ( GetSpecialFunction(special_function) != nullptr );
}


UserFunction* LogicInterpreter::GetSpecialFunction(const SpecialFunction::Code special_function)
{
    // on the first call, check which of the special functions exist
    if( m_specialFunctions.empty() )
    {
        for( const SpecialFunction::Definition& sf_definition : SpecialFunction::GetDefinitions() )
        {
            UserFunction* user_function = nullptr;

            try
            {
                if( GetSymbolTable().NameExists(sf_definition.name) )
                {
                    user_function = &assert_cast<UserFunction&>(
                        m_symbolTable.FindSymbolOfType(sf_definition.name, SymbolType::UserFunction)
                    );

                    // make sure that the function is defined in a valid way
                    if( sf_definition.returns != user_function->GetReturnType() ||
                        !sf_definition.ValidateParameters(user_function->GetParameterSymbolTypes()) )
                    {
                        // in CSPro 8.1, special function are checked in logic
                        ASSERT(m_engineData->PredatesCompiledLogicVersion(Serializer::Iteration_8_1_000_1));
                        user_function = nullptr;
                    }
                }
            }

            catch(...)
            {
                // in the future, perhaps symbols of other types should not be allowed to use the names of special functions
                ASSERT(user_function == nullptr);
            }

            m_specialFunctions.emplace_back(user_function);
        }
    }

    ASSERT(static_cast<size_t>(special_function) < m_specialFunctions.size());

    return m_specialFunctions[static_cast<size_t>(special_function)];
}
