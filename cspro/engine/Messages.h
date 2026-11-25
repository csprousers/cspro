#pragma once

#include <zMessageO/SystemMessageIssuer.h>

#define issaerror m_engineData->GetSystemMessageIssuer().Issue
#define issaerror_or_throw m_engineData->GetSystemMessageIssuer().IssueOrThrow
