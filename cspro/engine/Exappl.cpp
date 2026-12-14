//------------------------------------------------------------------------
//
//  EXAPPL.cpp    data and structures used by CSPRO executors
//
//------------------------------------------------------------------------
#include "StandardSystemIncludes.h"
#include "Comp.h"
#include "CompilerCreator.h"
#include "Engine.h"
#include "Exappl.h"
#include <zEngineO/ApplicationLoader.h>
#include <zEngineO/Block.h>
#include <zEngineO/RuntimeDriver.h>
#include <zEngineO/Userbar.h>
#include <zPlatformO/PlatformInterface.h>
#include <zUtilO/AppLoader.h>
#include <zUtilO/ExecutionStack.h>
#include <zMessageO/MessageEvaluator.h>
#include <zBridgeO/NPff.h>
#include <zListingO/ErrorLister.h>


// temporary...
#include <zAppO/Properties/ApplicationProperties.h>
#include <zHtml/UseHtmlDialogs.h>



//////////////////////////////////////////////////////////////////////////////
//
// --- constructor/destructor
//
//////////////////////////////////////////////////////////////////////////////

CEngineDriver::CEngineDriver(Application* pApplication, std::unique_ptr<RuntimeDriver> runtime_driver_for_interpreter,
                             CompilerCreator* compiler_creator/* = nullptr*/)
    :   m_pApplication(pApplication),
        m_engineData(&m_EngineArea.GetEngineData()),
        m_pEngineArea(&m_EngineArea),
        m_processSummary(std::make_shared<ProcessSummary>())
{
    ASSERT(m_pApplication != nullptr);
    SetUseHtmlDialogs(m_pApplication->GetApplicationProperties().UseHtmlDialogs); // remove related include files when this is removed

    // --- engine links
    //SAVY 10/15/03 for tab special values
    m_bTabProcessSpecial = false;
    m_pEngineDriver   = this;

#ifdef WIN_DESKTOP
    m_pEngineCompFunc = ( compiler_creator != nullptr ) ? compiler_creator->CreateCompiler(this) :
                                                          std::make_unique<CEngineCompFunc>(this);
#endif

    m_pEngineSettings = &m_EngineSettings;

    ASSERT( m_pEngineArea != 0 );
    m_pEngineArea->SetEngineDriver( this );

    // optionally set up the interpreter
    if( runtime_driver_for_interpreter != nullptr )
    {
        ASSERT(m_engineData->runtime_driver == nullptr);
        m_engineData->runtime_driver = std::move(runtime_driver_for_interpreter);

        m_pIntDriver = std::make_unique<CIntDriver>(*this);
    }

    // process options & flags
    m_Issamod       = ModuleType::Designer;
    m_ExMode        = 0;                // $MODE   for ENTRY & INDEX apps
    m_lpszExecutorLabel = nullptr;

    // basic arrays
    m_Dicxbase      = NULL;
    m_Secxbase      = NULL;
    m_Varxbase      = NULL;

    // --- associated or automatic files
    m_pPifFile      = NULL;

    m_TmpCtabTmp.Empty();

    // batch-skip management                   // victor Mar 14, 01
    m_bSkipping       = false;                 // "skipping" flag
    m_pSkippingSource = NULL;                  // skip-source description
    m_skippingSourceProcType = ProcType::None; // skip-source proc-type (ProcType::PreProc or ProcType::PostProc)
    m_pSkippingTarget = NULL;                  // skip-target description
    m_skippingTargetProcType = ProcType::None; // skip-source proc-type (ProcType::PreProc or ProcType::PostProc)

    // miscellaneous
    SetHasOutputDict( false ); // RHF Aug 23, 2002
    SetHasSomeInsDelSortOcc( false );

    SetUsePrevLimits( false ); // RHF May 14, 2003

    m_bBinaryLoaded = false;

    UpdateMessageIssuers();
}


CEngineDriver::CEngineDriver(CNPifFile* pPifFile, std::unique_ptr<RuntimeDriver> runtime_driver_for_interpreter)
    :   CEngineDriver(pPifFile->GetApplication(), std::move(runtime_driver_for_interpreter))
{
    SetPifFile(pPifFile);
}


CEngineDriver::~CEngineDriver()
{
    m_pEngineCompFunc.reset();
    m_pIntDriver.reset();

    ResetSkipping();                                    // victor Mar 14, 01
}


void CEngineDriver::BuildMessageManagers()
{
    if( m_pApplication->GetApplicationLoader() != nullptr )
    {
        try
        {
            if( m_engineData->system_message_manager == nullptr )
                m_engineData->system_message_manager = m_pApplication->GetApplicationLoader()->GetSystemMessages();

            if( m_engineData->user_message_manager == nullptr )
                m_engineData->user_message_manager = m_pApplication->GetApplicationLoader()->GetUserMessages();

            UpdateMessageIssuers();
        }

        catch( const ApplicationLoadException& APP_LOAD_TODO_exception )
        {
            // APP_LOAD_TODO when the application loader is complete, these exceptions should be caught elsewhere
            ErrorMessage::Display(APP_LOAD_TODO_exception);
        }
    }

    else
    {
        ASSERT(false); // APP_LOAD_TODO make sure this never happens
    }
}


//////////////////////////////////////////////////////////////////////////////
//
// --- batch-skip management                            // victor Mar 14, 01
//
//////////////////////////////////////////////////////////////////////////////

void CEngineDriver::SetSkipping( int iSymbol, int* aIndex, const ProcType proc_type, bool bTarget ) {
    m_bSkipping = true;

    CNDIndexes theIndex( ONE_BASED, aIndex );

    if( !bTarget ) {                    // skip-source
        ASSERT( m_pSkippingSource == NULL );
        m_pSkippingSource = new C3DObject( iSymbol, theIndex );
        m_skippingSourceProcType = proc_type;
    }
    else {                              // skip-target
        ASSERT( m_pSkippingTarget == NULL );
        m_pSkippingTarget = new C3DObject( iSymbol, theIndex );
        m_skippingTargetProcType = proc_type;
    }
}

//////////////////////////////////////////////////////////////////////////
// SetSkipping -> new 3d versions: SetSkippingSource + SetSkippingTarget
// rcl, Sept 04, 2004

void CEngineDriver::SetSkippingSource(C3DObject& theSourceObject, const ProcType proc_type) // rcl, Sept 04, 04
{
    m_bSkipping = true;

    ASSERT( !theSourceObject.getIndexes().isZeroBased() );
    ASSERT( m_pSkippingSource == NULL );
    m_pSkippingSource = new C3DObject( theSourceObject.GetSymbol(), theSourceObject.GetIndexes() );
    m_skippingSourceProcType = proc_type;
}

void CEngineDriver::SetSkippingTarget(C3DObject& theTargetObject, const ProcType proc_type)  // rcl, Sept 04, 04
{
    m_bSkipping = true;

    ASSERT( !theTargetObject.getIndexes().isZeroBased() );
    ASSERT( m_pSkippingTarget == NULL );
    m_pSkippingTarget = new C3DObject( theTargetObject.GetSymbol(), theTargetObject.GetIndexes() );
    m_skippingTargetProcType = proc_type;
}

//////////////////////////////////////////////////////////////////////////

void CEngineDriver::ResetSkipping( void ) {
    m_bSkipping = false;

    if( m_pSkippingSource != NULL )     // skip-source description
        delete m_pSkippingSource;
    if( m_pSkippingTarget != NULL )     // skip-target description
        delete m_pSkippingTarget;

    m_pSkippingSource = NULL;                  // skip-source description
    m_skippingSourceProcType = ProcType::None; // skip-source proc-type (ProcType::PreProc or ProcType::PostProc)
    m_pSkippingTarget = NULL;                  // skip-target description
    m_skippingTargetProcType = ProcType::None; // skip-source proc-type (ProcType::PreProc or ProcType::PostProc)
}


#include "helper.h"


static bool IsEndGroupReached(Symbol* pSourceSymbol, Symbol* pCurrentSymbol)
{
    bool bTargetReached = false;
    GROUPT* pCurrentGroupT=NULL;

    if( pCurrentSymbol->IsA(SymbolType::Variable) ) {
        pCurrentGroupT = LocalGetParent( (VART*) pCurrentSymbol );
    }
    else if( pCurrentSymbol->GetType() == SymbolType::Block ) {
        pCurrentGroupT = assert_cast<const EngineBlock*>(pCurrentSymbol)->GetGroupT();
    }
    else if( pCurrentSymbol->IsA(SymbolType::Group) ) {
        pCurrentGroupT=(GROUPT*) pCurrentSymbol;
    }
    if( pCurrentGroupT ) {
        GROUPT* pSourceGroupT=NULL;

        if( pSourceSymbol->IsA(SymbolType::Group) ) {
            pSourceGroupT=(GROUPT*)pSourceSymbol;
        }
        else if( pSourceSymbol->GetType() == SymbolType::Block ) {
            pSourceGroupT = assert_cast<const EngineBlock*>(pSourceSymbol)->GetGroupT();
        }
        else if( pSourceSymbol->IsA(SymbolType::Variable) ) {
            VART*   pVarT=(VART*)pSourceSymbol;
            pSourceGroupT = LocalGetParent( pVarT );
        }
        else {
            ASSERT(false);
        }

        if( pSourceGroupT ) {
            int iSourceSymbol = pSourceGroupT->GetSymbolIndex();

            // if pCurrentGroupT is not a son of pSourceGroupT
            bool bIsAncestor= pCurrentGroupT->IsAncestor( iSourceSymbol, false, true );
            if( !bIsAncestor )
                bTargetReached = true;
        }
    }

    return bTargetReached;
}

bool CEngineDriver::IsSkippingTargetReached( int iCurrentSymbol, CNDIndexes& aIndex ) {
    bool    bTargetReached = true;

    if( !m_bSkipping )
        return bTargetReached;

    if( m_pSkippingTarget->GetSymbol() < 0 ) {
        int     iSourceSymbol=-m_pSkippingTarget->GetSymbol();
        bTargetReached = IsEndGroupReached( NPT(iSourceSymbol), NPT(iCurrentSymbol) );
    }
    else {
        bool bFitSymbol=(m_pSkippingTarget->GetSymbol()==iCurrentSymbol);

        int iOcc[DIM_MAXDIM];

        //Make zero based
        for( int i=0; i < DIM_MAXDIM; i++ ) {
            iOcc[i] = m_pSkippingTarget->getIndexValue(i);
            iOcc[i] = ( iOcc[i] >= 1 ) ? iOcc[i]-1 : 0;
        }

        bool indices_match =
            iOcc[0] == aIndex.getIndexValue(0) &&
            iOcc[1] == aIndex.getIndexValue(1) &&
            iOcc[2] == aIndex.getIndexValue(2);

        if( bFitSymbol && indices_match )
            bTargetReached = true;

        // special processing to check if the target was a block that didn't
        // have any procs defined, which is why the target wasn't cleared from calling
        // the version of IsSkippingTargetReached below
        else if( !bFitSymbol && indices_match && NPT(m_pSkippingTarget->GetSymbol())->IsA(SymbolType::Block) )
            bTargetReached = true;

        else
            bTargetReached = false;
    }

    return bTargetReached;
}

//#else
bool CEngineDriver::IsSkippingTargetReached(int iCurrentSymbol, int* aIndex, const ProcType proc_type)
{
    // IsSkippingTargetReached: calculate if {iCurrentSymbol, aIndex, proc_type} is at or after m_pSkippingTarget
    bool    bTargetReached = true;

    if( !m_bSkipping )
        return bTargetReached;

    if( m_pSkippingTarget->GetSymbol() < 0 ) {
        int     iSourceSymbol=-m_pSkippingTarget->GetSymbol();
        bTargetReached = IsEndGroupReached( NPT(iSourceSymbol), NPT(iCurrentSymbol) );

        return bTargetReached;
    }

    // remark - in Batch, the control is never passed to external dicts

    // completing target coordinates
    int     iTargetSymbol = m_pSkippingTarget->GetSymbol();
    ProcType target_proc_type = m_skippingTargetProcType;
    SymbolType eTargetType = NPT(iTargetSymbol)->GetType();
    int     iTargetSymVar = 0;
    int     iTargetSymBlock = 0;
    int     iTargetOcc = 0;
    int     iTargetSymGroup;
    int     iTargetOrder;
    int     iTargetGroupOrder;
    int     iTargetLevel;

    if( eTargetType == SymbolType::Variable )
    {
        iTargetSymVar = iTargetSymbol;
        VART* pTargetVarT = VPT(iTargetSymVar);

        iTargetOcc = m_pSkippingTarget->getIndexValue( 0 ); // TRANSITION!

        iTargetSymGroup = pTargetVarT->GetOwnerGroup();
        GROUPT* pTargetGroupT = GPT(iTargetSymGroup);
        pTargetGroupT->GetItemIndex( iTargetSymVar, &iTargetOrder );
        pTargetGroupT->GetOwnerGPT()->GetItemIndex( iTargetSymGroup, &iTargetGroupOrder );
        iTargetLevel = pTargetVarT->GetLevel();
    }

    else if( eTargetType == SymbolType::Block )
    {
        iTargetSymBlock = iTargetSymbol;
        const EngineBlock& engine_block = GetSymbolEngineBlock(iTargetSymBlock);

        iTargetOcc = m_pSkippingTarget->getIndexValue(0);

        GROUPT* pTargetGroupT = engine_block.GetGroupT();
        iTargetSymGroup = pTargetGroupT->GetSymbolIndex();

        pTargetGroupT->GetItemIndex(iTargetSymBlock, &iTargetOrder);
        pTargetGroupT->GetOwnerGPT()->GetItemIndex(iTargetSymGroup, &iTargetGroupOrder);
        iTargetLevel = pTargetGroupT->GetLevel();
    }

    else
    {
        ASSERT(eTargetType == SymbolType::Group);
        iTargetSymGroup = iTargetSymbol;
        GROUPT* pTargetGroupT = GPT(iTargetSymGroup);
        pTargetGroupT->GetOwnerGPT()->GetItemIndex( iTargetSymGroup, &iTargetOrder );
        iTargetGroupOrder = iTargetOrder;
        iTargetLevel = pTargetGroupT->GetLevel();
    }

    // completing tested coordinates
    int     iTestedSymbol = iCurrentSymbol;
    ProcType tested_proc_type = proc_type;
    SymbolType eTestedType = NPT(iTestedSymbol)->GetType();
    int     iTestedSymVar = 0;
    int     iTestedSymBlock = 0;
    int     iTestedOcc = 0;
    int     iTestedSymGroup;
    int     iTestedOrder;
    int     iTestedGroupOrder;
    int     iTestedLevel;

    if( eTestedType == SymbolType::Variable )
    {
        iTestedSymVar = iTestedSymbol;
        VART* pTestedVarT = VPT(iTestedSymVar);
        iTestedOcc = aIndex[0];                        // TRANSITION!
        iTestedSymGroup = pTestedVarT->GetOwnerGroup();
        GROUPT* pTestedGroupT = GPT(iTestedSymGroup);
        pTestedGroupT->GetItemIndex( iTestedSymVar, &iTestedOrder );
        pTestedGroupT->GetOwnerGPT()->GetItemIndex( iTestedSymGroup, &iTestedGroupOrder );
        iTestedLevel = pTestedVarT->GetLevel();
    }

    else if( eTestedType == SymbolType::Block )
    {
        iTestedSymBlock = iTestedSymbol;
        const EngineBlock& engine_block = GetSymbolEngineBlock(iTestedSymBlock);

        iTestedOcc = aIndex[0];

        GROUPT* pTestedGroupT = engine_block.GetGroupT();
        iTestedSymGroup = pTestedGroupT->GetSymbolIndex();

        pTestedGroupT->GetItemIndex(iTestedSymBlock, &iTestedOrder);
        pTestedGroupT->GetOwnerGPT()->GetItemIndex(iTestedSymGroup, &iTestedGroupOrder);
        iTestedLevel = pTestedGroupT->GetLevel();
    }

    else
    {
        ASSERT(eTestedType == SymbolType::Group);
        iTestedSymGroup = iTestedSymbol;
        GROUPT* pTestedGroupT = GPT(iTestedSymGroup);
        pTestedGroupT->GetOwnerGPT()->GetItemIndex( iTestedSymGroup, &iTestedOrder );
        iTestedGroupOrder = iTestedOrder;
        iTestedLevel = pTestedGroupT->GetLevel();
    }

    if( iTestedLevel != iTargetLevel )
        bTargetReached = true;

    else if( eTargetType == SymbolType::Group ) {      // target is a Group
        if( eTestedType == SymbolType::Block || eTestedType == SymbolType::Variable ) { // ... tested is a block or VA
            bTargetReached = ( iTestedSymGroup != iTargetSymGroup );

            // RHF INIC Oct 17, 2003 Skip to ROSTER (Ejemplo: V1, V2, R1 todos en mismo form).
            // SKIP TO R1 en V1 generaba mensaje en V2 (ejecutaba el PreProc).
            if( GPT(iTargetSymGroup)->IsAncestor( iTestedSymGroup, false ) )
                bTargetReached = false;
            // RHF END Oct 17, 2003
        }
                                        // ... tested is a Group
        else if( !GPT(iTestedSymGroup)->IsAncestor( iTargetSymGroup, false ) )
            bTargetReached = ( iTestedOrder >= iTargetOrder );
        else
            bTargetReached = false;
    }

    else if( eTestedType == SymbolType::Group ) {      // target is a block or Var, testing a Group
        if( target_proc_type == ProcType::PreProc ) {
            bTargetReached = ( iTestedOrder > iTargetOrder );
        }
        else if( target_proc_type == ProcType::None ) { // RHF+VC Jun 06, 2001
            bTargetReached = true;// RHF+VC Jun 06, 2001
        }
        else if( target_proc_type == ProcType::OnFocus ) {
            bTargetReached = ( iTestedOrder > iTargetOrder );
        }
        else if( target_proc_type == ProcType::KillFocus ) {
            bTargetReached = ( iTestedGroupOrder >= iTargetGroupOrder );
        }
        else if( target_proc_type == ProcType::PostProc ) {
            bTargetReached = ( iTestedGroupOrder >= iTargetGroupOrder );
        }
        else {
            ASSERT(false);;
        }
    }

    else if( eTargetType == SymbolType::Block )
    {
        const EngineBlock& target_engine_block = GetSymbolEngineBlock(iTargetSymBlock);
        bool reached_block_or_field_in_block =
            ( iTargetSymBlock == iTestedSymBlock ) || target_engine_block.ContainsField(iTestedSymVar);
        bool block_or_field_in_same_group = ( iTargetSymGroup == iTestedSymGroup );

        if( reached_block_or_field_in_block || block_or_field_in_same_group )
        {
            if( iTestedOcc > iTargetOcc )
            {
                bTargetReached = true;
            }

            else if( iTestedOcc == iTargetOcc )
            {
                if( reached_block_or_field_in_block )
                {
                    bTargetReached = ( iTestedSymVar != 0 ) || ( tested_proc_type == target_proc_type );
                }

                else
                {
                    bTargetReached = ( iTestedOrder > iTargetOrder );
                }
            }

            else
            {
                bTargetReached = false;
            }
        }
    }

    else {                              // target is a Var, testing a Var

        if( iTestedSymVar == iTargetSymVar ) {
            if( iTestedOcc > iTargetOcc )
                bTargetReached = true;
            else if( iTestedOcc == iTargetOcc )
                bTargetReached = ( tested_proc_type == target_proc_type );
            else
                bTargetReached = false;
        }
        else if( iTestedSymGroup == iTargetSymGroup ) {
            if( iTestedOcc > iTargetOcc )
                bTargetReached = true;
            else if( iTestedOcc == iTargetOcc )
                bTargetReached = ( iTestedOrder > iTargetOrder );
            else
                bTargetReached = false;
        }
        else
            bTargetReached = false;     // MAYBE WRONG!!!
    }

    return bTargetReached;
}
//#endif
