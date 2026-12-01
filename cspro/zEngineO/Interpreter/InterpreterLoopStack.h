#pragma once

#include <zEngineO/EngineData.h>
#include <zEngineO/LoopStack.h>
#include <zEngineO/Messages/MessageIssuer.h>


class InterpreterLoopStack : public LoopStack, public MessageIssuer
{
public:
    InterpreterLoopStack(EngineData& engine_data)
        :   m_engineData(engine_data)
    {
    }

protected:
    // LoopStack overrides
    MessageIssuer& GetMessageIssuer() override
    {
        return *this;
    }

    // MessageIssuer overrides
    void IssueErrorWorker(const int message_number, ...) override
    {
        va_list parg;
        va_start(parg, message_number);

        m_engineData.GetSystemMessageIssuer().IssueVA(MessageType::Error, message_number, parg);

        va_end(parg);
    }

private:
    EngineData& m_engineData;
};
