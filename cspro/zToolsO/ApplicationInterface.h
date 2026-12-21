#pragma once


// --------------------------------------------------------------------------
// ApplicationInterface
//
// This class is an interface to access functionality with different
// cross-platform implementations.
// --------------------------------------------------------------------------

class ApplicationInterface
{
public:
    virtual ~ApplicationInterface() noexcept = default;

    // Creates an ApplicationInterface instance.
    // When using DLLs, this must be called in a place that has access to zEngineF.
    // Implemented in ApplicationInterfaceCreator.h.
    static cs::non_null_shared_or_raw_ptr<ApplicationInterface> Create();

    // Reads a barcode, displaying the (potentially empty) message text to the user.
    // If no barcode is read, return SharableString().
    virtual SharableString BarcodeRead(const std::string& message_text) = 0;

    // Returns whether the device is connected to any of the specified types.
    // Platform-specific implementations can choose to ignore the parameter flags.
    virtual bool IsNetworkConnected(bool wifi, bool mobile) = 0;
};
