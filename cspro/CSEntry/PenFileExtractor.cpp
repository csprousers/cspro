#include "StdAfx.h"

#ifdef _DEBUG

#include "PenFileExtractor.h"
#include <zToolsO/Encoders.h>
#include <zToolsO/FileIO.h>
#include <zToolsO/Serializer.h>
#include <zToolsO/TextFile.h>
#include <zMessageO/MessageDefinitions.h>
#include <zMessageO/MessageFile.h>
#include <zCapiO/CapiQuestionManager.h>


// --------------------------------------------------------------------------
// PenFileExtractorImpl declaration
// --------------------------------------------------------------------------

class PenFileExtractorImpl : public PenFileExtractor
{
public:
    PenFileExtractorImpl(const Serializer& ar);

private:
    void NotifyRead(const CDataDict& dictionary) override;
    void NotifyRead(const CDEFormFile& form_file) override;
    void NotifyRead(const MessageFile& message_file) override;
    void NotifyRead(const CapiQuestionManager& capi_question_manager) override;

private:
    std::string m_extractionDirectory;
};



// --------------------------------------------------------------------------
// MessageFileWriter declaration
//
// This class allows us to access protected members of MessageFile.
// --------------------------------------------------------------------------

class MessageFileWriter : public MessageFile
{
public:
    void Write(FileIO::TextFile& text_file) const;

private:
    static SharableString EscapeMessageIfNecessary(SharableString text);
};



// --------------------------------------------------------------------------
// PenFileExtractor + PenFileExtractorImpl
// --------------------------------------------------------------------------

std::unique_ptr<PenFileExtractor> PenFileExtractor::CreatePenFileExtractor(const Serializer& ar)
{
    return std::make_unique<PenFileExtractorImpl>(ar);
}


PenFileExtractorImpl::PenFileExtractorImpl(const Serializer& ar)
{
    // files will be stored in a directory on the desktop named after
    // the .pen file and the time of extraction
    std::string directory_name = SO::Concatenate(
        Path::GetFilenameWithoutExtension(ar.GetArchiveFilePath()),
        "-",
        IntToString(GetTimestamp())
    );

    m_extractionDirectory = Path::Combine(
        GetWindowsSpecialFolder(WindowsSpecialFolder::Desktop),
        Path::CreateValidFilename(std::move(directory_name))
    );

    FileIO::CreateDirectories(m_extractionDirectory);

    // show the directory where the files will go
    OpenContainingFolder(m_extractionDirectory);
}


void PenFileExtractorImpl::NotifyRead(const CDataDict& dictionary)
{
    const std::string filename = !dictionary.GetFilePath().empty()
        ? Path::GetFilename(dictionary.GetFilePath())
        : Path::AppendExtension(dictionary.GetName(), FileExtensions::Dictionary);

    const std::string file_path = Path::Combine(m_extractionDirectory, filename);

    dictionary.Save(file_path);

}


void PenFileExtractorImpl::NotifyRead(const CDEFormFile& form_file)
{
    const std::string filename = !form_file.GetFilePath().empty()
        ? Path::GetFilename(form_file.GetFilePath())
        : Path::AppendExtension(UTF8_TODO::GetUtf8(form_file.GetName()), FileExtensions::Form);

    const std::string file_path = Path::Combine(m_extractionDirectory, filename);

    form_file.Save(file_path);
}


void PenFileExtractorImpl::NotifyRead(const MessageFile& message_file)
{
    const std::string file_path = PortableFunctions::CreateFilePath(
        m_extractionDirectory,
        "Messages",
        FileExtensions::Message
    );

    FileIO::TextFile text_file;
    text_file.OpenForTextWritingCreate(file_path);

    static_assert(sizeof(MessageFileWriter) == sizeof(MessageFile));
    static_cast<const MessageFileWriter&>(message_file).Write(text_file);
}


void PenFileExtractorImpl::NotifyRead(const CapiQuestionManager& capi_question_manager)
{
    const std::string file_path = PortableFunctions::CreateFilePath(
        m_extractionDirectory,
        "Question Text",
        FileExtensions::QuestionText
    );

    ASSERT(!capi_question_manager.IsModified());
    const_cast<CapiQuestionManager&>(capi_question_manager).Save(file_path);
}



// --------------------------------------------------------------------------
// MessageFileWriter
// --------------------------------------------------------------------------

void MessageFileWriter::Write(FileIO::TextFile& text_file) const
{
    ASSERT(!m_languageSets.empty());
    const LanguageSet& primary_language_set = m_languageSets.front();

    // extract logic string literals and determine the maximum message
    // number, which will be used while formatting the messages
    std::vector<SharableString> logic_string_literals;
    int max_message_number = 0;

    for( const LanguageSet& language_set : m_languageSets )
    {
        for( const auto& [message_number, message_text] : language_set.numbered_messages )
        {
            if( MessageDefinitions::IsUnnumberedMessage(message_number) )
            {
                logic_string_literals.emplace_back(message_text);
            }

            else if( message_number > max_message_number )
            {
                max_message_number = message_number;
            }
        }
    }

    const int max_number_length = IntToStringLength(max_message_number);

    // write the numbered messages
    bool wrote_numbered_messages_header = false;

    for( const LanguageSet& language_set : m_languageSets )
    {
        auto numbered_message_itr = std::find_if(
            language_set.numbered_messages.cbegin(), language_set.numbered_messages.cend(),
            [&](const auto& message_number_and_text) { return !MessageDefinitions::IsUnnumberedMessage(message_number_and_text.first); }
        );

        if( numbered_message_itr == language_set.numbered_messages.cend() )
            continue;

        if( !wrote_numbered_messages_header )
        {
            text_file.WriteLine("// Numbered messages");
            wrote_numbered_messages_header = true;
        }

        text_file.WriteLine();

        if( !language_set.language_name.empty() )
            text_file.WriteFormattedLine("Language=%s\n", language_set.language_name.c_str());

        for( ; numbered_message_itr != language_set.numbered_messages.cend(); ++numbered_message_itr )
        {
            const int message_number = numbered_message_itr->first;
            const SharableString& message_text = numbered_message_itr->second;

            if( MessageDefinitions::IsUnnumberedMessage(message_number) )
                continue;

            // only write the message if the text is different from the primary language set
            std::map<int, SharableString>::const_iterator lookup;

            if( &language_set == &primary_language_set ||
                ( lookup = primary_language_set.numbered_messages.find(message_number) ) == primary_language_set.numbered_messages.cend() ||
                lookup->second != message_text )
            {
                text_file.WriteFormattedString("%-*d ", max_number_length, message_number);
                text_file.WriteLine(*EscapeMessageIfNecessary(message_text));
            }
        }
    }

    // write the translations
    bool wrote_translations_header = false;

    for( const LanguageSet& language_set : m_languageSets )
    {
        if( language_set.text_translations.empty() )
            continue;

        if( !wrote_translations_header )
        {
            if( wrote_numbered_messages_header )
                text_file.WriteString("\n\n");

            text_file.WriteLine("// String literal translations");
            wrote_translations_header = true;
        }

        text_file.WriteLine();

        for( const auto& [original_text, translated_text] : language_set.text_translations )
        {
            text_file.WriteString(language_set.language_name)
                     .WriteString("(")
                     .WriteString(Encoders::ToLogicString(original_text))
                     .WriteString(") ")
                     .WriteLine(*EscapeMessageIfNecessary(translated_text));
        }
    }

    // write the string literals
    if( !logic_string_literals.empty() )
    {
        if( wrote_numbered_messages_header || wrote_translations_header )
            text_file.WriteString("\n\n");

        text_file.WriteLine("// String literals used in logic when calling message functions");
        text_file.WriteLine("/*\n");

        for( const SharableString& logic_string_literal : logic_string_literals )
            text_file.WriteLine(Encoders::ToLogicString(*logic_string_literal));

        text_file.WriteLine("\n*/");
    }
}


SharableString MessageFileWriter::EscapeMessageIfNecessary(SharableString text)
{
    constexpr size_t QuoteCharsAdded = 2;
    std::string logic_string = Encoders::ToLogicString(*text);
    ASSERT(logic_string.length() >= ( text->length() + QuoteCharsAdded ));

    if( logic_string.length() > ( text->length() + QuoteCharsAdded ) )
        return logic_string;

    return text;
}


#endif // _DEBUG
