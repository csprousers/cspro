#include "stdafx.h"
#include "IncludesRT.h"


Engine::Value LogicInterpreter::ex_scope_change(const int program_index)
{
    const auto& scope_change_node = GetNode<Nodes::ScopeChange>(program_index);
    ASSERT(scope_change_node.program_index != -1);

    const RAII::PushOnVectorAndPopOnDestruction scope_change_holder(m_scopeChangeNodeIndices, &scope_change_node);

    return ExecuteInstructions(scope_change_node.program_index);
}


void LogicInterpreter::IterateOverScopeChangeNodes(const std::function<bool(const Nodes::ScopeChange&)>& callback_function)
{
    auto scope_change_node_indices_crend = m_scopeChangeNodeIndices.crend();

    for( auto scope_change_node_indices_itr = m_scopeChangeNodeIndices.crbegin();
         scope_change_node_indices_itr != scope_change_node_indices_crend;
         ++scope_change_node_indices_itr )
    {
        ASSERT(*scope_change_node_indices_itr != nullptr);

        if( !callback_function(*(*scope_change_node_indices_itr)) )
            return;
    }
}
