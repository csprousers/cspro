#pragma once

#include <zMessageO/SystemMessageIssuer.h>

class LogicInterpreter;
class RuntimeResultsView;


class RuntimeResultsSystemMessageIssuer : public SystemMessageIssuer
{
public:
    RuntimeResultsSystemMessageIssuer(LogicInterpreter* interpreter, RuntimeResultsView& runtime_results_view, const bool prefix_source);

protected:
    void OnIssue(MessageType message_type, int message_number, const std::string& message_text) override;

    void OnIssue(const Logic::ParserMessage& parser_message) override;

    void OnAbort(const std::string& message_text) override;

private:
    RuntimeResultsView& m_runtimeResultsView;
    bool m_prefixSource;
};
