#include "StandardSystemIncludes.h"
#include "Comp.h"
#include "Engdrv.h"
#include "IntDrive.h"
#include "ParadataDriver.h"
#include <zEngineO/ApplicationLoader.h>
#include <zPlatformO/PlatformInterface.h>
#include <zAppO/Application.h>
#include <zMessageO/Messages.h>
#include <zMessageO/MessageEvaluator.h>
#include <zMessageO/MessageManager.h>
#include <zMessageO/RuntimeMessage.h>
#include <zMessageO/SystemMessageIssuer.h>
#include <zMessageO/VariableArgumentsMessageParameterEvaluator.h>
#include <zListingO/ErrorLister.h>
#include <zListingO/Lister.h>
#include <zParadataO/Logger.h>


namespace
{
    class EngineVariableArgumentsMessageParameterEvaluator : public VariableArgumentsMessageParameterEvaluator
    {
    public:
        EngineVariableArgumentsMessageParameterEvaluator(CIntDriver* const interpreter)
            :   m_interpreter(interpreter)
        {
        }

        SharableString GetProc() override
        {
            return ( m_interpreter != nullptr ) ? m_interpreter->GetCurrentProcName() :
                                                  "Unknown";
        }

    private:
        CIntDriver* m_interpreter;
    };


    class EngineSystemMessageIssuer : public SystemMessageIssuer
    {
    public:
        EngineSystemMessageIssuer(CEngineDriver* const pEngineDriver, Listing::ErrorLister* const compiler_error_lister)
            :   SystemMessageIssuer(std::make_unique<EngineVariableArgumentsMessageParameterEvaluator>(pEngineDriver->m_pIntDriver.get())),
                m_pEngineDriver(pEngineDriver),
                m_callOnSystemMessage(false)
        {
        }

        void SetCallOnSystemMessage()
        {
            m_callOnSystemMessage = true;
        }

    protected:
        void OnIssue(const MessageType message_type, const int message_number, const std::string& message_text) override
        {
            ASSERT(message_type != MessageType::User);

            // special processing for abort messages
            if( message_type == MessageType::Abort )
            {
                if( m_pEngineDriver->GetCompilerErrorLister() != nullptr )
                {
                    m_pEngineDriver->GetCompilerErrorLister()->Write(message_text);
                }

                else if( m_pEngineDriver->m_engineData->lister != nullptr )
                {
                    m_pEngineDriver->m_engineData->lister->Write(message_type, message_number, message_text);
                }
            }

            else if( m_pEngineDriver->GetCompilerErrorLister() == nullptr )
            {
                // quit if the user supressed the system message
                if( m_callOnSystemMessage && !m_pEngineDriver->m_pIntDriver->ExecuteOnSystemMessage(message_type, message_number, message_text) )
                    return;

                // create the paradata event if necessary
                std::unique_ptr<Paradata::MessageEvent> message_event;
                std::unique_ptr<EngineParadataDriver>& paradata_driver = m_pEngineDriver->m_pIntDriver->m_paradataDriver;

                if( Paradata::Logger::IsOpen() )
                    message_event = paradata_driver->CreateMessageEvent(message_type, message_number, message_text);

                // display the message
                m_pEngineDriver->GetSystemMessageManager().IncrementMessageCount(message_number);

                const RuntimeMessage runtime_message { message_number, message_number, message_text };

                const int selected_button_number = m_pEngineDriver->HandleErrorMessage(message_type, runtime_message);

                // log the paradata message event
                if( message_event != nullptr )
                {
                    // there is only one button for system errors
                    if( Issamod == ModuleType::Entry )
                        message_event->SetPostDisplayReturnValue(selected_button_number);

                    paradata_driver->RegisterAndLogEvent(std::move(message_event));
                }
            }

#ifdef WIN_DESKTOP
            else
            {
                // eventually, when all compilation errors use Logic::ParserMessage, all compilation errors
                // should be routed to the method below, but for now, we have to translate the error to a parser message
                const Logic::ParserMessage parser_message = m_pEngineDriver->m_pEngineCompFunc->CreateParserMessageFromIssaError(message_type, message_number, message_text);
                OnIssue(parser_message);
            }
#endif
        }

        void OnIssue(const Logic::ParserMessage& parser_message) override
        {
            // the runtime engine ignores deprecation warnings
            if( parser_message.IsDeprecationWarning() )
                return;

            if( m_pEngineDriver->GetCompilerErrorLister() != nullptr )
            {
                m_pEngineDriver->GetCompilerErrorLister()->Write(parser_message);
            }

            else
            {
                ASSERT(false);
            }
        }

        void OnAbort(const std::string& message_text) override
        {
            m_pEngineDriver->CloseListerAndWriteFiles();

            // JH 11/29/06 - if we got here we are about to show "implement clean up"
            // or some other such less than informative message so at least show the
            // real error first.
            ErrorMessage::Display(message_text);

            WindowsDesktopMessage::Send(WM_IMSA_ENGINEABORT);

#ifndef WIN_DESKTOP
            if( PlatformInterface::GetInstance()->GetApplicationInterface() != nullptr )
                PlatformInterface::GetInstance()->GetApplicationInterface()->EngineAbort();
#endif
            exit(0);
        }

    private:
        CEngineDriver* m_pEngineDriver;
        bool m_callOnSystemMessage;
    };
}


void CEngineDriver::UpdateMessageIssuers(const bool set_on_system_message_defined/* = false*/)
{
    // if an OnSystemMessage function is defined, we only need to update that property
    if( set_on_system_message_defined )
    {
        auto system_message_issuer = std::dynamic_pointer_cast<EngineSystemMessageIssuer, SystemMessageIssuer>(
            m_engineData->system_message_issuer
        );

        if( system_message_issuer != nullptr )
        {
            system_message_issuer->SetCallOnSystemMessage();
            return;
        }
    }

    // otherwise set up the system message issuer
    m_engineData->system_message_issuer.reset();

    if( m_pApplication->GetApplicationLoader() != nullptr )
        m_engineData->system_message_issuer = m_pApplication->GetApplicationLoader()->GetSystemMessageIssuer();

    if( m_engineData->system_message_issuer == nullptr )
        m_engineData->system_message_issuer = std::make_unique<EngineSystemMessageIssuer>(this, m_compilerErrorLister.get());

    // set up the user message evaluator
    if( m_userMessageManager != nullptr )
        m_userMessageEvaluator = std::make_unique<MessageEvaluator>(m_userMessageManager->GetSharedMessageFile());
}


int CEngineDriver::HandleErrorMessage(const MessageType message_type, const RuntimeMessage& runtime_message)
{
    if( m_engineData->lister != nullptr )
        m_engineData->lister->Write(message_type, runtime_message.message_number_for_display, runtime_message.message_text);

    return 1;
}


int CIntDriver::HandleErrorMessage_INTERPRETER_DLL_TODO(const MessageType message_type, const RuntimeMessage& runtime_message)
{
    return m_pEngineDriver->HandleErrorMessage(message_type, runtime_message);
}
