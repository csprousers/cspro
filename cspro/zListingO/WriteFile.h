#pragma once

namespace Listing { class WriteFile; }


class Listing::WriteFile
{
protected:
    WriteFile() noexcept = default;

public:
    virtual ~WriteFile() noexcept = default;

    virtual void WriteLine(SharableString text) = 0;
};
