#pragma once


namespace MessageDefinitions
{
    constexpr int MaxExpectedUnnumberedMessages = 10000;

    constexpr int MinNumber = 1;
    constexpr int MaxNumber = std::numeric_limits<int>::max() - MaxExpectedUnnumberedMessages;

    constexpr bool IsUnnumberedMessage(const int message_number) { return ( message_number > MaxNumber ); }
}
