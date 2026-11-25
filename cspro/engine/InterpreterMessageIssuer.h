#pragma once

#include <zEngineO/EngineData.h>
#include <zEngineO/Messages/MessageIssuer.h>


class InterpreterMessageIssuer : public MessageIssuer
{
public:
    InterpreterMessageIssuer(EngineData& engine_data)
        :   m_engineData(engine_data)
    {
    }

protected:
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
