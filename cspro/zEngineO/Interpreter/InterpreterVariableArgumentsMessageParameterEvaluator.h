#pragma once

#include <zEngineO/Interpreter/LogicInterpreter.h>
#include <zMessageO/VariableArgumentsMessageParameterEvaluator.h>


class InterpreterVariableArgumentsMessageParameterEvaluator : public VariableArgumentsMessageParameterEvaluator
{
public:
    InterpreterVariableArgumentsMessageParameterEvaluator(LogicInterpreter* const interpreter)
        :   m_interpreter(interpreter)
    {
    }

    SharableString GetProc() override
    {
        if( m_interpreter != nullptr )
            return m_interpreter->GetCurrentProcName();

        return ReturnProgrammingError("Unknown");
    }

private:
    LogicInterpreter* m_interpreter;
};
