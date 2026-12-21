#include "StdAfx.h"

#ifdef _DEBUG

#include "PenFileExtractor.h"
#include <zToolsO/FileIO.h>
#include <zToolsO/Serializer.h>
#include <zCapiO/CapiQuestionManager.h>


class PenFileExtractorImpl : public PenFileExtractor
{
public:
    PenFileExtractorImpl(const Serializer& ar);

private:
    void NotifyRead(const CDataDict& dictionary) override;
    void NotifyRead(const CDEFormFile& form_file) override;
    void NotifyRead(const CapiQuestionManager& capi_question_manager) override;

private:
    std::string m_extractionDirectory;
};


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


#endif // _DEBUG
