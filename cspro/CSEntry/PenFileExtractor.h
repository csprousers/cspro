#pragma once

#if defined(_DEBUG) && defined(WIN_DESKTOP)

#include <CSEntry/UWM.h>

class CapiQuestionManager;
class CDataDict;
class CDEFormFile;
class MessageFile;


class PenFileExtractor
{
public:
    virtual ~PenFileExtractor() = default;

    template<typename T>
    static void NotifyRead(const Serializer& ar, const T& object);

    static std::unique_ptr<PenFileExtractor> CreatePenFileExtractor(const Serializer& ar);

private:
    virtual void NotifyRead(const CDataDict& dictionary) = 0;
    virtual void NotifyRead(const CDEFormFile& form_file) = 0;
    virtual void NotifyRead(const MessageFile& message_file) = 0;
    virtual void NotifyRead(const CapiQuestionManager& capi_question_manager) = 0;
};



// --------------------------------------------------------------------------
// inline implementations
// --------------------------------------------------------------------------

template<typename T>
void PenFileExtractor::NotifyRead(const Serializer& ar, const T& object)
{
    PenFileExtractor* const pen_file_extractor = WindowsDesktopMessage::Send<PenFileExtractor*>(
        UWM::CSEntry::GetPenFileExtractor, &ar
    );

    if( pen_file_extractor != nullptr )
        pen_file_extractor->NotifyRead(object);
}

#endif
