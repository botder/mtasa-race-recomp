#include "StdInc.h"

#ifndef WM_MOUSEWHEEL
#define WM_MOUSEWHEEL 0x020A
#endif

struct CNodeAddress
{
    short sRegion;
    short sIndex;
};

enum
{
    TAB_TASKS = 0,
    TAB_LOCATION = 1,
    TAB_DEFAULT_TASK = 2,
    TAB_MISC = 3,
    TAB_COUNT = 4
};

static unsigned long ulActiveColors [ TAB_COUNT ] = { 0xAA008000, 0xAA00EEFF, 0xAA1C51FE, 0xAA561CFE };
static unsigned long ulInactiveColors [ TAB_COUNT ] = { 0xAA408040, 0xAA5EF4FF, 0xAA5E84FF, 0xAA7D50FE };
static unsigned long ulTextColors [ TAB_COUNT ] = { 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000 };

CElementEdit* g_pElementEdit = NULL;


CElementEdit::~CElementEdit ( void )
{
    if ( m_pVehicleChangePage )
    {
        delete m_pVehicleChangePage;
    }

    if ( m_pSpawnpointPage )
    {
        delete m_pSpawnpointPage;
    }

    if ( m_pPickupPage )
    {
        delete m_pPickupPage;
    }

    if ( m_pObjectPage )
    {
        delete m_pObjectPage;
    }

    if ( m_pCheckpointPage )
    {
        delete m_pCheckpointPage;
    }

    if ( m_pInputPage )
    {
        delete m_pInputPage;
    }

    g_pElementEdit = NULL;
}


void CElementEdit::Clone ( void )
{
    CEditorElement* pNew = NULL;
    CVector vecPosition;
    CVector vecRotation;
    CVector* pvecTarget = g_pEditor->GetRaceEditor ()->GetCamera ()->GetTarget ();

    switch ( m_pElement->GetType () )
    {
        case ELEMENT_OBJECT:
        {
            CClientObject* pObject = static_cast < CClientObject* > ( m_pElement->GetEntity () );
            unsigned long ulModelID = pObject->GetModel ();
            pObject->GetRotationRadians ( vecRotation );

            CVector vecOldPosition;
            m_pElement->GetPosition ( vecOldPosition );
            if ( !m_bControl )
            {
                vecPosition.fX = pvecTarget->fX;
                vecPosition.fY = pvecTarget->fY + 1.5f;
                vecPosition.fZ = pvecTarget->fZ + pObject->GetDistanceFromCentreOfMassToBaseOfModel ();
            }
            else
            {
                vecPosition = vecOldPosition;
            }

            pNew = g_pEditor->GetRaceEditor ()->GetData ()->CreateObject ( ulModelID );
            break;
        }

        case ELEMENT_SPAWNPOINT:
        {
            CEditorData* pData = g_pEditor->GetRaceEditor ()->GetData ();
            if ( pData->CountSpawnpoints () < 32 )
            {
                pNew = pData->CreateSpawnpoint ();
                m_pElement->GetPosition ( vecPosition );
                m_pElement->GetRotation ( vecRotation );

                CVector vecOldPosition;
                m_pElement->GetPosition ( vecOldPosition );
                if ( !m_bControl )
                {
                    vecPosition.fX = pvecTarget->fX;
                    vecPosition.fY = pvecTarget->fY + 1.5f;
                    vecPosition.fZ = vecOldPosition.fZ;
                }
                else
                {
                    vecPosition = vecOldPosition;
                }
            }
            else
            {
                g_pEditor->GetMessageBox ()->Show ( "Too many spawnpoints! (max 32)", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
                return;
            }
            break;
        }

        case ELEMENT_CHECKPOINT:
        {
            CEditorData* pData = g_pEditor->GetRaceEditor ()->GetData ();
            if ( pData->CountCheckpoints () < 255 )
            {
                g_pEditor->GetRaceEditor ()->GetData ()->GetLastCheckpoint ();
                CEditorCheckpoint* pNewCheckpoint = pData->CreateCheckpoint ();

                CVector vecOldPosition;
                m_pElement->GetPosition ( vecOldPosition );
                if ( !m_bControl )
                {
                    vecPosition.fX = pvecTarget->fX;
                    vecPosition.fY = pvecTarget->fY + 1.5f;
                    vecPosition.fZ = pvecTarget->fZ;
                }
                else
                {
                    vecPosition = vecOldPosition;
                }

                CEditorCheckpoint* pCheckpoint = static_cast < CEditorCheckpoint* > ( m_pElement );
                pNewCheckpoint->SetSize ( pCheckpoint->GetSize () );

                unsigned long ulType = pCheckpoint->GetCheckpointType ();
                if ( ulType == CClientCheckpoint::TYPE_NONE )
                {
                    pCheckpoint->SetCheckpointType ( CClientCheckpoint::TYPE_NORMAL );
                }
                pNewCheckpoint->SetCheckpointType ( ulType );

                unsigned char ucRed, ucGreen, ucBlue;
                static_cast < CEditorCheckpoint* > ( m_pElement )->GetColor ( ucRed, ucGreen, ucBlue );
                pNewCheckpoint->SetColor ( ucRed, ucGreen, ucBlue );
                pNewCheckpoint->SetVehicle ( static_cast < CEditorCheckpoint* > ( m_pElement )->GetVehicle () );
                pNew = pNewCheckpoint;
            }
            else
            {
                g_pEditor->GetMessageBox ()->Show ( "Too many checkpoints! (max 255)", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
                return;
            }
            break;
        }

        case ELEMENT_PICKUP:
        {
            CPickup* pPickup = static_cast < CEditorPickup* > ( m_pElement )->GetPickup ();
            switch ( pPickup->GetType () )
            {
                case PICKUP_VEHICLECHANGE:
                {
                    pNew = g_pEditor->GetRaceEditor ()->GetData ()->CreatePickup ( g_pEditor->GetRaceEditor ()->GetPickupManager ()->AddVehicleChange ( 0, *pvecTarget ) );
                    unsigned long ulVehicleID = static_cast < CVehicleChangePickup* > ( pPickup )->GetVehicle ();
                    static_cast < CVehicleChangePickup* > ( static_cast < CEditorPickup* > ( pNew )->GetPickup () )->SetVehicle ( ulVehicleID );
                    break;
                }

                case PICKUP_NITRO:
                {
                    pNew = g_pEditor->GetRaceEditor ()->GetData ()->CreatePickup ( g_pEditor->GetRaceEditor ()->GetPickupManager ()->AddNitro ( 0xFFFFFFFF, *pvecTarget ) );
                    break;
                }

                case PICKUP_REPAIR:
                {
                    pNew = g_pEditor->GetRaceEditor ()->GetData ()->CreatePickup ( g_pEditor->GetRaceEditor ()->GetPickupManager ()->AddRepair ( 0, *pvecTarget ) );
                    break;
                }
            }

            CVector vecOldPosition;
            m_pElement->GetPosition ( vecOldPosition );
            if ( !m_bControl )
            {
                vecPosition.fX = pvecTarget->fX;
                vecPosition.fY = pvecTarget->fY + 1.5f;
                vecPosition.fZ = pvecTarget->fZ;
            }
            else
            {
                vecPosition = vecOldPosition;
            }
            break;
        }

        default:
            return;
    }

    if ( pNew )
    {
        pNew->SetPosition ( vecPosition );
        pNew->SetRotation ( vecRotation );
        g_pEditor->GetRaceEditor ()->GetData ()->Add ( pNew );

        bool bShift = m_bShift;
        bool bControl = m_bControl;
        Select ( pNew );

        if ( bControl && !bShift )
        {
            g_pEditor->GetMessageBox ()->Show ( "WARNING: The selected element has been cloned on top of itself.", 5000, 0xFF0080FF, 0xFF000000, 0.035f );
        }

        if ( bShift || ( pvecTarget->fX == 0 && pvecTarget->fY == 0 && pvecTarget->fZ == 0 ) )
        {
            g_pEditor->GetRaceEditor ()->PlaceNew ( pNew );
        }
    }
}


void CElementEdit::Callback_ChangeName ( CMenuItem* pItem )
{
    g_pElementEdit->m_pInputPage->SetInputCallback ( Callback_Name );
    g_pElementEdit->m_pInputPage->SetTitle ( "Change name" );
    g_pElementEdit->m_pInputPage->SetDescription ( "Enter the new name:" );
    g_pElementEdit->m_pInputPage->SetInput ( "" );
    g_pElementEdit->m_pInputPage->SetIntegerInput ( false );
    g_pElementEdit->m_pMenu->SetPage ( g_pElementEdit->m_pInputPage );
}


void CElementEdit::Callback_ChangePosition ( CMenuItem* pItem )
{
    CVector vecPosition;
    g_pElementEdit->m_pElement->GetPosition ( vecPosition );

    g_pElementEdit->m_pInputPage->SetInputCallback ( Callback_Position );
    g_pElementEdit->m_pInputPage->SetTitle ( "Change position" );

    char szDescription [ 256 ];
    _snprintf ( szDescription, 255, "Enter a new position (current position: %f %f %f):", vecPosition.fX, vecPosition.fY, vecPosition.fZ );
    g_pElementEdit->m_pInputPage->SetDescription ( szDescription );
    g_pElementEdit->m_pInputPage->SetInput ( "" );
    g_pElementEdit->m_pInputPage->SetFloatInput ( true );
    g_pElementEdit->m_pMenu->SetPage ( g_pElementEdit->m_pInputPage );
}


void CElementEdit::Callback_ChangeRotation ( CMenuItem* pItem )
{
    CVector vecRotation;
    g_pElementEdit->m_pElement->GetRotation ( vecRotation );

    g_pElementEdit->m_pInputPage->SetInputCallback ( Callback_Rotation );
    g_pElementEdit->m_pInputPage->SetTitle ( "Change rotation" );

    char szDescription [ 256 ];
    _snprintf ( szDescription, 255, "Enter a new rotation (current rotation: %f %f %f):", vecRotation.fX, vecRotation.fY, vecRotation.fZ );
    g_pElementEdit->m_pInputPage->SetDescription ( szDescription );
    g_pElementEdit->m_pInputPage->SetInput ( "" );
    g_pElementEdit->m_pInputPage->SetFloatInput ( true );
    g_pElementEdit->m_pMenu->SetPage ( g_pElementEdit->m_pInputPage );
}


void CElementEdit::Callback_SetCheckpointVehicle ( CMenuItem* pItem )
{
    g_pEditor->ShowVehicleGroups ( g_pElementEdit->m_pMenu, Callback_CheckpointVehicle );
}


void CElementEdit::Callback_SetSize ( CMenuItem* pItem )
{
    g_pElementEdit->m_pInputPage->SetInputCallback ( Callback_CheckpointSize );
    g_pElementEdit->m_pInputPage->SetTitle ( "Set size" );
    g_pElementEdit->m_pInputPage->SetDescription ( "Enter a size value (range 0.05 to 3.95, 1.0 is default):" );
    g_pElementEdit->m_pInputPage->SetInput ( "" );
    g_pElementEdit->m_pInputPage->SetIntegerInput ( false );
    g_pElementEdit->m_pMenu->SetPage ( g_pElementEdit->m_pInputPage );
}


void CElementEdit::Callback_SetColor ( CMenuItem* pItem )
{
    g_pElementEdit->m_pInputPage->SetInputCallback ( Callback_CheckpointColor );
    g_pElementEdit->m_pInputPage->SetTitle ( "Set color" );
    g_pElementEdit->m_pInputPage->SetDescription ( "Enter the RGB value (RRR GGG BBB):" );
    g_pElementEdit->m_pInputPage->SetInput ( "" );
    g_pElementEdit->m_pInputPage->SetIntegerInput ( false );
    g_pElementEdit->m_pMenu->SetPage ( g_pElementEdit->m_pInputPage );
}


void CElementEdit::Callback_SetRespawnTime ( CMenuItem* pItem )
{
    g_pElementEdit->m_pInputPage->SetInputCallback ( Callback_RespawnTime );
    g_pElementEdit->m_pInputPage->SetTitle ( "Set respawn time" );
    g_pElementEdit->m_pInputPage->SetIntegerInput ( true );
    g_pElementEdit->m_pInputPage->SetInput ( "" );
    g_pElementEdit->m_pInputPage->SetDescription ( "Enter the respawn interval for the selected pickup in seconds (0 = infinite)" );
    g_pElementEdit->m_pMenu->SetPage ( g_pElementEdit->m_pInputPage );
}


void CElementEdit::Callback_SetPickupVehicle ( CMenuItem* pItem )
{
    g_pEditor->ShowVehicleGroups ( g_pElementEdit->m_pMenu, Callback_PickupVehicle );
}


void CElementEdit::DrawDefaultTask ( void )
{
    // The shipped file has a breakpoint here
    __asm int 3

    CTask* pTask = static_cast < CClientCivilian* > ( m_pElement->GetEntity () )->GetGameCivilian ()->GetPedIntelligence ()->GetTaskManager ()->GetTask ( 4 );
    if ( pTask && pTask->GetTaskType () == 912 )
    {
        DrawWanderTask ( reinterpret_cast < CTaskComplexWander* > ( pTask ) );
    }
}


CElementEdit::CElementEdit ( CClientManager* pManager, CMenuManager* pMenuManager, CMenu* pMenu )
{
    g_pElementEdit = this;

    m_pManager = pManager;
    m_pMenuManager = pMenuManager;
    m_pMainMenu = pMenu;
    m_p3DMarker = NULL;
    m_pElement = NULL;
    m_pRadarMarker = NULL;
    m_bRight = false;
    m_bLeft = false;
    m_bForward = false;
    m_bBackward = false;
    m_bUp = false;
    m_bDown = false;
    m_bControl = false;
    m_bShift = false;
    m_bSlow = false;
    m_bSnap = false;
    m_bDeleteReleased = true;
    m_bCloneReleased = true;
    m_bTypeReleased = true;
    m_bRedUp = false;
    m_bRedDown = false;
    m_bGreenUp = false;
    m_bGreenDown = false;
    m_bBlueUp = false;
    m_bBlueDown = false;
    m_bViewDown = false;
    m_bEditingColor = false;
    m_sWheel = 0;
    m_bSizeUp = false;
    m_bSizeDown = false;
    m_bMenuVisible = false;
    m_bMenuAllowed = true;
    m_pfnCallback = NULL;

    m_pMenu = m_pMenuManager->Create ();
    m_pMenu->SetPosition ( CVector2D ( 0.03f, 0.005f ) );
    m_pMenu->SetVisible ( false );

    m_pInputPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_INPUT );

    m_pCheckpointPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pCheckpointPage->SetTitle ( "Edit checkpoint" );
    m_pObjectPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pObjectPage->SetTitle ( "Edit object" );
    m_pPickupPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pPickupPage->SetTitle ( "Edit pickup" );
    m_pSpawnpointPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pSpawnpointPage->SetTitle ( "Edit spawnpoint" );
    m_pVehicleChangePage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pVehicleChangePage->SetTitle ( "Edit vehicle change pickup" );

    CMenuItem* pItem = m_pCheckpointPage->AddItem ( Callback_ChangeName );
    pItem->SetText ( "Change name" );
    pItem = m_pCheckpointPage->AddItem ( Callback_ChangePosition );
    pItem->SetText ( "Change position" );
    pItem = m_pCheckpointPage->AddItem ( Callback_SetCheckpointVehicle );
    pItem->SetText ( "Set vehicle-change vehicle" );
    pItem = m_pCheckpointPage->AddItem ( Callback_ClearCheckpointVehicle );
    pItem->SetText ( "Clear vehicle-change vehicle" );
    pItem = m_pCheckpointPage->AddItem ( Callback_SetSize );
    pItem->SetText ( "Set size" );
    pItem = m_pCheckpointPage->AddItem ( Callback_SetColor );
    pItem->SetText ( "Set color" );

    pItem = m_pObjectPage->AddItem ( Callback_ChangeName );
    pItem->SetText ( "Change name" );
    pItem = m_pObjectPage->AddItem ( Callback_ChangePosition );
    pItem->SetText ( "Change position" );
    pItem = m_pObjectPage->AddItem ( Callback_ChangeRotation );
    pItem->SetText ( "Change rotation" );

    pItem = m_pPickupPage->AddItem ( Callback_ChangeName );
    pItem->SetText ( "Change name" );
    pItem = m_pPickupPage->AddItem ( Callback_ChangePosition );
    pItem->SetText ( "Change position" );
    pItem = m_pPickupPage->AddItem ( Callback_SetRespawnTime );
    pItem->SetText ( "Set respawn time" );

    pItem = m_pSpawnpointPage->AddItem ( Callback_ChangeName );
    pItem->SetText ( "Change name" );
    pItem = m_pSpawnpointPage->AddItem ( Callback_ChangePosition );
    pItem->SetText ( "Change position" );

    pItem = m_pVehicleChangePage->AddItem ( Callback_ChangeName );
    pItem->SetText ( "Change name" );
    pItem = m_pVehicleChangePage->AddItem ( Callback_ChangePosition );
    pItem->SetText ( "Change position" );
    pItem = m_pVehicleChangePage->AddItem ( Callback_SetRespawnTime );
    pItem->SetText ( "Set respawn time" );
    pItem = m_pVehicleChangePage->AddItem ( Callback_SetPickupVehicle );
    pItem->SetText ( "Set vehicle" );

    m_fWidth = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportWidth () );
    m_fHeight = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportHeight () );
    m_iFontHeight = static_cast < int > ( m_fWidth / ( m_fWidth * 0.00877193f + 50.0f ) );
    m_iTab = TAB_TASKS;
    m_fTabTop = 3.0f * ( m_fHeight * 0.25f );
    m_fTabHeight = m_fHeight * 0.25f;
    m_fTabLeft = m_fWidth * ( 2.0 / 9.0 );
    m_fTabRight = m_fWidth - m_fTabLeft;
    m_fTabY1 = m_fTabTop - m_fHeight * 0.037037037f;
    m_fTabY2 = m_fTabTop;
    m_fTabWidth = m_fTabRight * 0.125f;
}


bool CElementEdit::ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam )
{
    if ( m_pElement )
    {
        bool bDown = false;

        switch ( uMsg )
        {
            case WM_KEYDOWN:
            {
                bDown = true;

                if ( wParam == VK_ESCAPE )
                {
                    if ( m_bEditingColor )
                    {
                        m_pMenu->SetVisible ( true );
                        m_bMenuVisible = true;
                        m_bEditingColor = false;
                        g_pEditor->GetMessageBox ()->SetVisible ( false );
                        return true;
                    }

                    if ( m_bMenuVisible && m_pMenu->GetHistoryIndex () >= 1 )
                    {
                        if ( g_pEditor->GetObjectBrowser ()->IsActive () )
                        {
                            g_pEditor->GetObjectBrowser ()->Hide ();
                        }

                        m_pMenu->Back ();
                        return true;
                    }

                    Deselect ( false );
                    return true;
                }

                switch ( wParam )
                {
                    case '1':
                        m_iTab = TAB_TASKS;
                        break;
                    case '2':
                        m_iTab = TAB_LOCATION;
                        break;
                    case '3':
                        m_iTab = TAB_DEFAULT_TASK;
                        break;
                    case '4':
                        m_iTab = TAB_MISC;
                        break;
                }
                break;
            }

            case WM_MOUSEWHEEL:
            {
                m_sWheel += HIWORD ( wParam );
                return true;
            }
        }

        if ( uMsg >= WM_KEYDOWN && uMsg <= WM_KEYUP )
        {
            switch ( wParam )
            {
                case VK_RIGHT:
                {
                    m_bRight = bDown;
                    return true;
                }

                case VK_LEFT:
                {
                    m_bLeft = bDown;
                    break;
                }

                case VK_UP:
                {
                    m_bForward = bDown;
                    m_bSizeUp = bDown;
                    return true;
                }

                case VK_DOWN:
                {
                    m_bBackward = bDown;
                    m_bSizeDown = bDown;
                    return true;
                }

                case VK_HOME:
                {
                    m_bUp = bDown;
                    return true;
                }

                case VK_END:
                {
                    m_bDown = bDown;
                    return true;
                }

                case VK_CONTROL:
                {
                    m_bControl = bDown;
                    return true;
                }

                case VK_INSERT:
                {
                    m_bSnap = bDown;
                    return true;
                }

                case VK_SHIFT:
                {
                    m_bShift = bDown;
                    break;
                }

                case 'X':
                {
                    m_bSlow = bDown;
                    break;
                }

                case VK_F9:
                {
                    if ( bDown )
                    {
                        if ( m_bCloneReleased )
                        {
                            Clone ();
                            g_pEditor->GetElementList ()->Refresh ();
                            g_pEditor->GetCheckpointOrder ()->Refresh ();
                            m_bCloneReleased = false;
                        }
                    }
                    else
                    {
                        m_bCloneReleased = true;
                    }
                    break;
                }

                case VK_DELETE:
                {
                    if ( bDown )
                    {
                        if ( m_bDeleteReleased )
                        {
                            g_pEditor->GetRaceEditor ()->GetData ()->Delete ( m_pElement );
                            g_pEditor->GetRaceEditor ()->SetPlacing ( false );
                            Deselect ( true );
                            m_bDeleteReleased = false;
                        }
                    }
                    else
                    {
                        m_bDeleteReleased = true;
                    }
                    break;
                }

                case VK_F12:
                {
                    if ( bDown )
                    {
                        if ( m_bTypeReleased )
                        {
                            SwitchCheckpointType ();
                            m_bTypeReleased = false;
                        }
                    }
                    else
                    {
                        m_bTypeReleased = true;
                    }
                    break;
                }

                case VK_F3:
                {
                    if ( bDown && m_bMenuAllowed )
                    {
                        m_bMenuVisible = !m_bMenuVisible;
                        m_pMenu->SetVisible ( m_bMenuVisible );
                    }
                    break;
                }

                case VK_F6:
                {
                    if ( bDown && !m_bViewDown )
                    {
                        CVector vecPosition;
                        m_pElement->GetPosition ( vecPosition );
                        vecPosition.fX += 10.0f;
                        vecPosition.fZ += 20.0f;
                        g_pEditor->GetManager ()->GetCamera ()->SetView ( &vecPosition, &CVector () );
                    }

                    m_bViewDown = bDown;
                    return true;
                }

                case VK_F2:
                {
                    if ( g_pElementEdit->m_pElement )
                    {
                        g_pEditor->GetRaceEditor ()->PlaceNew ( g_pElementEdit->m_pElement );
                        return true;
                    }
                    break;
                }
            }
        }
    }

    return false;
}


void CElementEdit::DrawStatus ( void )
{
    for ( int i = 0; i < TAB_COUNT; i++ )
    {
        unsigned long ulColor = ulInactiveColors [ i ];
        float fLeft = i * m_fTabWidth + m_fTabLeft;
        if ( m_iTab == i )
        {
            ulColor = ulActiveColors [ i ];
        }

        g_pGame->GetHud ()->Draw2DPolygon ( fLeft, m_fTabY1, fLeft + m_fTabWidth, m_fTabY1, fLeft, m_fTabY2, fLeft + m_fTabWidth, m_fTabY2, ulColor );

        char szTitle [ 20 ] = "";
        switch ( i )
        {
            case TAB_TASKS:
                strcpy ( szTitle, "Tasks" );
                break;
            case TAB_LOCATION:
                strcpy ( szTitle, "Location" );
                break;
            case TAB_DEFAULT_TASK:
                strcpy ( szTitle, "Default Task" );
                break;
            case TAB_MISC:
                strcpy ( szTitle, "Misc" );
                break;
            default:
                szTitle [ 0 ] = 0;
                break;
        }

        g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( fLeft + 10.0f ),
                                            static_cast < int > ( m_fTabY1 + 5.0f ),
                                            static_cast < int > ( fLeft + m_fTabWidth - 10.0f ),
                                            static_cast < int > ( m_fTabY2 ),
                                            ulTextColors [ m_iTab ], szTitle, 1.0f, 0 );
    }

    g_pGame->GetHud ()->Draw2DPolygon ( m_fTabLeft, m_fTabTop, m_fWidth, m_fTabTop, m_fTabLeft, m_fHeight, m_fWidth, m_fHeight, ulActiveColors [ m_iTab ] );

    switch ( m_iTab )
    {
        case TAB_TASKS:
            DrawTasks ();
            break;
        case TAB_LOCATION:
            DrawLocation ();
            break;
        case TAB_DEFAULT_TASK:
            DrawDefaultTask ();
            break;
        case TAB_MISC:
            break;
        default:
            return;
    }
}


void CElementEdit::DoPulse ( void )
{
    if ( m_pElement )
    {
        if ( m_pElement->GetType () == 5 )
        {
            DrawStatus ();
        }

        CVector vecPosition;
        CVector vecRotation;
        float fSpeed = 1.0f;
        float fSize = 0;
        m_pElement->GetPosition ( vecPosition );
        m_pElement->GetRotation ( vecRotation );

        if ( !m_bMenuVisible )
        {
            if ( m_sWheel != 0 )
            {
                int iClicks;
                float fTurn;
                int iStep = 0;
                if ( m_bShift )
                {
                    iClicks = m_sWheel / 120;
                    fTurn = iClicks * 0.785398f;
                }
                else if ( m_bSlow )
                {
                    iClicks = m_sWheel / 120;
                    fTurn = iClicks * 0.024543688f;
                }
                else
                {
                    iClicks = m_sWheel / 120;
                    fTurn = iClicks * 0.1963495f;
                }
                vecRotation.fX += fTurn;

                int iWheel = m_sWheel;
                m_sWheel = 0;

                if ( m_pElement->GetType () == ELEMENT_CHECKPOINT )
                {
                    CEditorCheckpoint* pCheckpoint = static_cast < CEditorCheckpoint* > ( m_pElement );
                    if ( !m_bControl )
                    {
                        float fNewSize = pCheckpoint->GetSize () + iWheel * 0.008333334f;
                        if ( fNewSize > 15.8f )
                        {
                            fNewSize = 15.8f;
                        }
                        else if ( fNewSize < 0.2f )
                        {
                            fNewSize = 0.2f;
                        }
                        pCheckpoint->SetSize ( fNewSize );
                    }
                    else
                    {
                        unsigned char ucRed = 0;
                        unsigned char ucGreen = 0;
                        unsigned char ucBlue = 0;
                        pCheckpoint->GetColor ( ucRed, ucGreen, ucBlue );

                        int iRed = ucRed;
                        int iGreen = ucGreen;
                        int iBlue = ucBlue;
                        iStep = 12;
                        if ( m_bShift )
                        {
                            iStep = 64;
                        }
                        iClicks *= iStep;

                        if ( iClicks > 0 )
                        {
                            if ( iRed == 255 && iBlue == 0 && iGreen < 255 )
                            {
                                iGreen += iClicks;
                            }
                            else if ( iGreen == 255 && iBlue == 0 && iRed > 0 )
                            {
                                iRed -= iClicks;
                            }
                            else if ( iRed == 0 && iGreen == 255 && iBlue < 255 )
                            {
                                iBlue += iClicks;
                            }
                            else if ( iRed == 0 && iBlue == 255 && iGreen > 0 )
                            {
                                iGreen -= iClicks;
                            }
                            else if ( iGreen == 0 && iBlue == 255 && iRed < 255 )
                            {
                                iRed += iClicks;
                            }
                            else if ( iRed == 255 && iGreen == 0 && iBlue > 0 )
                            {
                                iBlue -= iClicks;
                            }
                            else
                            {
                                iRed = 0;
                                iGreen = 0;
                                iBlue = 255;
                            }
                        }
                        else
                        {
                            iClicks = -iClicks;

                            if ( iRed == 255 && iBlue == 0 && iGreen > 0 )
                            {
                                iGreen -= iClicks;
                            }
                            else if ( iGreen == 255 && iBlue == 0 && iRed < 255 )
                            {
                                iRed += iClicks;
                            }
                            else if ( iRed == 0 && iGreen == 255 && iBlue > 0 )
                            {
                                iBlue -= iClicks;
                            }
                            else if ( iRed == 0 && iBlue == 255 && iGreen < 255 )
                            {
                                iGreen += iClicks;
                            }
                            else if ( iGreen == 0 && iBlue == 255 && iRed > 0 )
                            {
                                iRed -= iClicks;
                            }
                            else if ( iRed == 255 && iGreen == 0 && iBlue < 255 )
                            {
                                iBlue += iClicks;
                            }
                            else
                            {
                                iRed = 0;
                                iGreen = 0;
                                iBlue = 255;
                            }
                        }

                        if ( iRed > 255 )
                            iRed = 255;
                        if ( iGreen > 255 )
                            iGreen = 255;
                        if ( iBlue > 255 )
                            iBlue = 255;
                        if ( iRed < 0 )
                            iRed = 0;
                        if ( iGreen < 0 )
                            iGreen = 0;
                        if ( iBlue < 0 )
                            iBlue = 0;

                        pCheckpoint->SetColor ( iRed, iGreen, iBlue );
                    }
                }
            }

            if ( m_pElement->GetType () == ELEMENT_CHECKPOINT )
            {
                CEditorCheckpoint* pCheckpoint = static_cast < CEditorCheckpoint* > ( m_pElement );
                unsigned char ucRed = 0;
                unsigned char ucGreen = 0;
                unsigned char ucBlue = 0;
                pCheckpoint->GetColor ( ucRed, ucGreen, ucBlue );

                bool bChanged = false;
                unsigned char ucStep = 1;
                if ( m_bShift )
                {
                    ucStep = 16;
                }

                if ( m_bRedUp )
                {
                    if ( ucRed + ucStep <= 255 )
                    {
                        ucRed += ucStep;
                        bChanged = true;
                    }
                    else if ( ucRed != 255 )
                    {
                        ucRed = 255;
                        bChanged = true;
                    }
                }
                else if ( m_bRedDown )
                {
                    if ( ucRed - ucStep >= 0 )
                    {
                        ucRed -= ucStep;
                        bChanged = true;
                    }
                    else if ( ucRed != 0 )
                    {
                        ucRed = 0;
                        bChanged = true;
                    }
                }

                if ( m_bGreenUp )
                {
                    if ( ucGreen + ucStep <= 255 )
                    {
                        ucGreen += ucStep;
                        bChanged = true;
                    }
                    else if ( ucGreen != 255 )
                    {
                        ucGreen = 255;
                        bChanged = true;
                    }
                }
                else if ( m_bGreenDown )
                {
                    if ( ucGreen - ucStep >= 0 )
                    {
                        ucGreen -= ucStep;
                        bChanged = true;
                    }
                    else if ( ucGreen != 0 )
                    {
                        ucGreen = 0;
                        bChanged = true;
                    }
                }

                if ( m_bBlueUp )
                {
                    if ( ucBlue + ucStep <= 255 )
                    {
                        ucBlue += ucStep;
                        bChanged = true;
                    }
                    else if ( ucBlue != 255 )
                    {
                        ucBlue = 255;
                        bChanged = true;
                    }
                }
                else if ( m_bBlueDown )
                {
                    if ( ucBlue - ucStep >= 0 )
                    {
                        ucBlue -= ucStep;
                        bChanged = true;
                    }
                    else if ( ucBlue != 0 )
                    {
                        ucBlue = 0;
                        bChanged = true;
                    }
                }

                if ( bChanged )
                {
                    pCheckpoint->SetColor ( ucRed, ucGreen, ucBlue );

                    char szMessage [ 255 ] = "";
                    sprintf ( szMessage, "Checkpoint color: Red: %d  Green: %d  Blue: %d", ucRed, ucGreen, ucBlue );
                    g_pEditor->GetMessageBox ()->Show ( szMessage, 2000, 0xAA80FFFF, 0xFF000000, 0.035f );
                }

                if ( m_bEditingColor )
                {
                    if ( m_bSizeUp )
                    {
                        pCheckpoint->SetSize ( pCheckpoint->GetSize () + 1.0f );
                        if ( pCheckpoint->GetSize () > 15.8f )
                        {
                            pCheckpoint->SetSize ( 15.8f );
                        }
                    }

                    if ( m_bSizeDown )
                    {
                        pCheckpoint->SetSize ( pCheckpoint->GetSize () - 1.0f );
                        if ( pCheckpoint->GetSize () < 0.2f )
                        {
                            pCheckpoint->SetSize ( 0.2f );
                        }
                    }
                }
            }

            if ( !m_bControl )
            {
                if ( m_bSnap )
                {
                    float fGround = g_pGame->GetWorld ()->FindGroundZFor3DPosition ( &vecPosition );
                    if ( fGround == 0 )
                    {
                        CVector vecTop = vecPosition;
                        vecTop.fZ = 1000.0f;
                        fGround = g_pGame->GetWorld ()->FindGroundZFor3DPosition ( &vecTop );
                    }

                    float fWater = 0;
                    if ( g_pGame->GetWorld ()->GetWaterLevel ( &vecPosition, &fWater, true, NULL ) && fWater > fGround )
                    {
                        fGround = fWater;
                    }

                    if ( m_pElement->GetType () == ELEMENT_OBJECT )
                    {
                        vecPosition.fZ = fGround + static_cast < CClientObject* > ( m_pEntity )->GetDistanceFromCentreOfMassToBaseOfModel ();
                    }
                    else if ( m_pElement->GetType () == ELEMENT_SPAWNPOINT )
                    {
                        vecPosition.fZ = fGround + static_cast < CClientVehicle* > ( m_pElement->GetEntity () )->GetDistanceFromCentreOfMassToBaseOfModel ();
                    }
                    else if ( m_pElement->GetType () == ELEMENT_CHECKPOINT )
                    {
                        CClientCheckpoint* pCheckpoint = static_cast < CClientCheckpoint* > ( m_pElement->GetEntity () );
                        switch ( pCheckpoint->GetCheckpointType () )
                        {
                            case CClientCheckpoint::TYPE_NORMAL:
                            case CClientCheckpoint::TYPE_NONE:
                                vecPosition.fZ = fGround;
                                break;
                            case CClientCheckpoint::TYPE_CORONA:
                                vecPosition.fZ = fGround + pCheckpoint->GetSize () * 1.05;
                                break;
                        }
                    }
                }

                if ( !m_bEditingColor )
                {
                    if ( m_bShift )
                    {
                        fSpeed = 10.0f;
                    }
                    else if ( m_bSlow )
                    {
                        fSpeed = 0.05f;
                    }

                    if ( m_bRight )
                    {
                        vecPosition.fX += fSpeed * 0.025f;
                    }

                    if ( m_bLeft )
                    {
                        vecPosition.fX -= fSpeed * 0.025f;
                    }

                    if ( m_bForward )
                    {
                        vecPosition.fY += fSpeed * 0.025f;
                    }

                    if ( m_bBackward )
                    {
                        vecPosition.fY -= fSpeed * 0.025f;
                    }

                    if ( !m_bSnap )
                    {
                        if ( m_bUp )
                        {
                            vecPosition.fZ += fSpeed * 0.025f;
                        }

                        if ( m_bDown )
                        {
                            vecPosition.fZ -= fSpeed * 0.025f;
                        }
                    }
                }
            }
            else
            {
                if ( m_pElement->GetType () == ELEMENT_CHECKPOINT && m_bSnap )
                {
                    CClientCheckpoint* pCheckpoint = static_cast < CClientCheckpoint* > ( m_pElement->GetEntity () );
                    pCheckpoint->SetColor ( 0, 0, 255, 255 );
                }

                if ( m_pElement->GetType () == ELEMENT_OBJECT || m_pElement->GetType () == ELEMENT_SPAWNPOINT )
                {
                    if ( m_bSnap )
                    {
                        if ( m_bShift )
                        {
                            vecRotation.fX = 0;
                        }
                        vecRotation.fY = 0;
                        vecRotation.fZ = 0;
                    }
                    else
                    {
                        if ( m_bShift )
                        {
                            fSpeed = 5.0f;
                        }
                        else if ( m_bSlow )
                        {
                            fSpeed = 0.05f;
                        }

                        if ( m_bRight )
                        {
                            vecRotation.fX += fSpeed * 0.015f;
                        }

                        if ( m_bLeft )
                        {
                            vecRotation.fX -= fSpeed * 0.015f;
                        }

                        if ( m_pElement->GetType () == ELEMENT_OBJECT )
                        {
                            if ( m_bForward )
                            {
                                vecRotation.fY += fSpeed * 0.015f;
                            }

                            if ( m_bBackward )
                            {
                                vecRotation.fY -= fSpeed * 0.015f;
                            }

                            if ( m_bUp )
                            {
                                vecRotation.fZ += fSpeed * 0.015f;
                            }

                            if ( m_bDown )
                            {
                                vecRotation.fZ -= fSpeed * 0.015f;
                            }
                        }
                    }
                }
            }
        }

        while ( vecRotation.fX >= 6.283184f )
        {
            vecRotation.fX -= 6.283184f;
        }
        while ( vecRotation.fY >= 6.283184f )
        {
            vecRotation.fY -= 6.283184f;
        }
        while ( vecRotation.fZ >= 6.283184f )
        {
            vecRotation.fZ -= 6.283184f;
        }

        m_pElement->SetRotation ( vecRotation );
        m_pElement->SetPosition ( vecPosition );

        if ( m_pElement->GetType () == ELEMENT_OBJECT )
        {
            CBoundingBox* pBoundingBox = static_cast < CClientObject* > ( m_pEntity )->GetBoundingBox ();
            if ( pBoundingBox )
            {
                fSize = pBoundingBox->fRadius;
                vecPosition.fZ += fSize;
            }
        }
        else if ( m_pElement->GetType () == ELEMENT_SPAWNPOINT )
        {
            CBoundingBox* pBoundingBox = static_cast < CClientVehicle* > ( m_pElement->GetEntity () )->GetBoundingBox ();
            if ( pBoundingBox )
            {
                fSize = pBoundingBox->fRadius;
                vecPosition.fZ += fSize;
            }
        }
        else if ( m_pElement->GetType () == ELEMENT_CHECKPOINT )
        {
            fSize = 10.0f;
            vecPosition.fZ += 8.0f;
        }
        else if ( m_pElement->GetType () == ELEMENT_PICKUP )
        {
            fSize = 2.0f;
            vecPosition.fZ += 2.5f;
        }
        else if ( m_pElement->GetType () == 5 )
        {
            fSize = 1.5f;
            vecPosition.fZ += 1.65f;
        }

        vecPosition.fZ += 1.5f;
        m_p3DMarker = g_pGame->Get3DMarkers ()->CreateMarker ( 12345, 5, &vecPosition, fSize * 0.5f, 0.2f );
        if ( m_p3DMarker )
        {
            if ( m_bControl && ( m_pElement->GetType () == ELEMENT_OBJECT || m_pElement->GetType () == ELEMENT_SPAWNPOINT ) )
            {
                m_p3DMarker->SetColor ( 0x8000 );
                if ( m_pRadarMarker )
                {
                    m_pRadarMarker->SetColor ( 0, 128, 0, 255 );
                }
            }
            else
            {
                m_p3DMarker->SetColor ( 0xFFFF );
                if ( m_pRadarMarker )
                {
                    m_pRadarMarker->SetColor ( 255, 255, 0, 255 );
                }
            }
        }

        if ( m_pRadarMarker )
        {
            m_pElement->GetPosition ( vecPosition );
            m_pRadarMarker->SetPosition ( vecPosition );
        }
    }
}


void CElementEdit::Deselect ( bool bPlaced )
{
    if ( m_pElement )
    {
        g_pEditor->GetRaceEditor ()->GetData ()->UpdateCheckpoints ();

        if ( g_pEditor->GetRaceEditor ()->GetCamera ()->GetPlacing () == m_pElement )
        {
            g_pEditor->GetRaceEditor ()->GetCamera ()->SetPlacing ( NULL );
            g_pEditor->GetManager ()->GetCamera ()->SetDistance ( 120.0f );
        }

        m_pElement = NULL;
        g_pEditor->GetElementList ()->Refresh ();
        g_pEditor->GetCheckpointOrder ()->Refresh ();

        m_pMainMenu->SetVisible ( true );
        m_pMenu->SetVisible ( false );
        m_pMenu->SetPage ( NULL );

        if ( m_pRadarMarker )
        {
            m_pRadarMarker->SetVisible ( false );
        }

        if ( g_pEditor->GetMessageBox ()->IsVisible () )
        {
            g_pEditor->GetMessageBox ()->SetVisible ( true );
        }

        if ( m_pfnCallback )
        {
            m_pfnCallback ( bPlaced );
        }
        m_pfnCallback = NULL;
    }

    m_bMenuVisible = false;
}


void CElementEdit::SwitchCheckpointType ( void )
{
    switch ( m_pElement->GetType () )
    {
        case ELEMENT_CHECKPOINT:
        {
            CClientCheckpoint* pCheckpoint = static_cast < CClientCheckpoint* > ( m_pElement->GetEntity () );
            switch ( pCheckpoint->GetCheckpointType () )
            {
                case CClientCheckpoint::TYPE_NORMAL:
                case CClientCheckpoint::TYPE_NONE:
                {
                    pCheckpoint->SetCheckpointType ( CClientCheckpoint::TYPE_CORONA );

                    CVector vecPosition;
                    pCheckpoint->GetPosition ( vecPosition );
                    vecPosition.fZ += pCheckpoint->GetSize () * 1.05;
                    pCheckpoint->SetPosition ( vecPosition );
                    break;
                }

                case CClientCheckpoint::TYPE_CORONA:
                {
                    pCheckpoint->SetCheckpointType ( CClientCheckpoint::TYPE_NORMAL );

                    CVector vecPosition;
                    pCheckpoint->GetPosition ( vecPosition );
                    vecPosition.fZ -= pCheckpoint->GetSize () * 1.05;
                    pCheckpoint->SetPosition ( vecPosition );

                    CEditorCheckpoint* pLast = g_pEditor->GetRaceEditor ()->GetData ()->GetLastCheckpoint ();
                    if ( pLast && pLast->GetEntity () == pCheckpoint )
                    {
                        pCheckpoint->SetCheckpointType ( CClientCheckpoint::TYPE_NONE );
                        pLast->SetNext ( NULL );
                    }
                    break;
                }
            }
            break;
        }
    }
}


void CElementEdit::SetCallback ( ElementEditCallback pfnCallback )
{
    m_pfnCallback = pfnCallback;
}


void CElementEdit::Select ( CEditorElement* pElement )
{
    m_bEditingColor = false;

    if ( !m_pRadarMarker )
    {
        m_pRadarMarker = g_pEditor->GetManager ()->GetRadarMarkerManager ()->Create ( 0xFFFFFFFF );
    }

    if ( m_pRadarMarker )
    {
        m_pRadarMarker->SetVisible ( true );
    }

    m_pElement = pElement;
    if ( pElement->GetType () == ELEMENT_OBJECT )
    {
        m_pEntity = m_pElement->GetEntity ();
        g_pEditor->GetMessageBox ()->Show ( "Use arrow keys and Home/End to move. Hold control to rotate. Shift to speed up. F3 for properties. F9 to clone. Delete to remove.", 10000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }
    else if ( m_pElement->GetType () == ELEMENT_SPAWNPOINT )
    {
        m_pEntity = m_pElement->GetEntity ();
        g_pEditor->GetMessageBox ()->Show ( "Use arrow keys and Home/End to move. Hold control to rotate. Shift to speed up. F3 for properties. F9 to clone. Delete to remove.", 10000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }
    else if ( m_pElement->GetType () == ELEMENT_CHECKPOINT )
    {
        m_pEntity = m_pElement->GetEntity ();
        g_pEditor->GetMessageBox ()->Show ( "Use arrow keys and Home/End to move. Shift to speed up. F3 for properties. F9 to clone. F12 to change type. Delete to remove.", 10000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }
    else if ( m_pElement->GetType () == ELEMENT_PICKUP )
    {
        m_pEntity = m_pElement->GetEntity ();
        g_pEditor->GetMessageBox ()->Show ( "Use arrow keys and Home/End to move. Shift to speed up. F3 for properties. F9 to clone. Delete to remove.", 10000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }
    else if ( m_pElement->GetType () == 5 )
    {
        m_pEntity = m_pElement->GetEntity ();
        g_pEditor->GetMessageBox ()->Show ( "Selected civilian!", 10000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }

    m_bRight = false;
    m_bLeft = false;
    m_bForward = false;
    m_bBackward = false;
    m_bUp = false;
    m_bDown = false;
    m_bControl = false;
    m_bShift = false;
    m_bSlow = false;
    m_bSnap = false;
    m_bDeleteReleased = true;
    m_bCloneReleased = true;
    m_bTypeReleased = true;

    m_pMenu->SetPage ( NULL );
    switch ( pElement->GetType () )
    {
        case ELEMENT_CHECKPOINT:
        {
            m_pMenu->SetPage ( m_pCheckpointPage );
            break;
        }

        case ELEMENT_OBJECT:
        {
            m_pMenu->SetPage ( m_pObjectPage );
            break;
        }

        case ELEMENT_PICKUP:
        {
            CPickup* pPickup = static_cast < CEditorPickup* > ( pElement )->GetPickup ();
            if ( pPickup )
            {
                if ( pPickup->GetType () != PICKUP_VEHICLECHANGE )
                {
                    m_pMenu->SetPage ( m_pPickupPage );
                }
                else
                {
                    m_pMenu->SetPage ( m_pVehicleChangePage );
                }
            }
            break;
        }

        case ELEMENT_SPAWNPOINT:
        {
            m_pMenu->SetPage ( m_pSpawnpointPage );
            break;
        }
    }

    m_pMainMenu->SetVisible ( false );
    m_pMenu->SetVisible ( false );
    m_bMenuVisible = false;
    m_bMenuAllowed = true;
}


bool CElementEdit::IsSelected ( void )
{
    return m_pElement != NULL;
}


CMenu* CElementEdit::GetMenu ( void )
{
    return m_pMenu;
}


void CElementEdit::Callback_Name ( CMenuPage* pPage )
{
    char szName [ 64 ];
    pPage->GetInput ( szName, sizeof ( szName ) );

    if ( g_pElementEdit->m_pElement && strlen ( szName ) > 0 )
    {
        g_pElementEdit->m_pElement->SetName ( szName );

        char szMessage [ 128 ];
        sprintf ( szMessage, "Name changed to '%s'!", szName );
        g_pEditor->GetMessageBox ()->Show ( szMessage, 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
        g_pElementEdit->m_pMenu->Back ();
    }
    else
    {
        g_pEditor->GetMessageBox ()->Show ( "The name needs to be atleast 1 letter!", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
    }
}


void CElementEdit::Callback_Position ( CMenuPage* pPage )
{
    char szInput [ 64 ];
    pPage->GetInput ( szInput, sizeof ( szInput ) );

    if ( g_pElementEdit->m_pElement && strlen ( szInput ) > 0 )
    {
        CVector vecPosition ( -1000000.0f, -1000000.0f, -1000000.0f );
        sscanf ( szInput, "%f %f %f", &vecPosition.fX, &vecPosition.fY, &vecPosition.fZ );

        if ( vecPosition.fX != -1000000.0f && vecPosition.fY != -1000000.0f && vecPosition.fZ != -1000000.0f )
        {
            g_pElementEdit->m_pElement->SetPosition ( vecPosition );

            char szMessage [ 128 ];
            sprintf ( szMessage, "Element moved to %f %f %f", vecPosition.fX, vecPosition.fY, vecPosition.fZ );
            g_pEditor->GetMessageBox ()->Show ( szMessage, 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
            g_pElementEdit->m_pMenu->Back ();
        }
        else
        {
            g_pEditor->GetMessageBox ()->Show ( "Invalid data entered. Please enter three floating point numbers separated by spaces.", 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
            g_pElementEdit->m_pInputPage->SetInput ( "" );
        }
    }
}


void CElementEdit::Callback_Rotation ( CMenuPage* pPage )
{
    char szInput [ 64 ];
    pPage->GetInput ( szInput, sizeof ( szInput ) );

    if ( g_pElementEdit->m_pElement && strlen ( szInput ) > 0 )
    {
        CVector vecOldRotation;
        g_pElementEdit->m_pElement->GetRotation ( vecOldRotation );

        CVector vecRotation ( -1000000.0f, -1000000.0f, -1000000.0f );
        sscanf ( szInput, "%f %f %f", &vecRotation.fX, &vecRotation.fY, &vecRotation.fZ );

        if ( vecRotation.fX != -1000000.0f )
        {
            if ( vecRotation.fY == -1000000.0f )
            {
                vecRotation.fY = vecOldRotation.fY;
                vecRotation.fZ = vecOldRotation.fZ;
            }
            else if ( vecRotation.fZ == -1000000.0f )
            {
                vecRotation.fZ = vecOldRotation.fZ;
            }

            g_pElementEdit->m_pElement->SetRotation ( vecRotation );

            char szMessage [ 128 ];
            sprintf ( szMessage, "Element rotated to %f %f %f", vecRotation.fX, vecRotation.fY, vecRotation.fZ );
            g_pEditor->GetMessageBox ()->Show ( szMessage, 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
            g_pElementEdit->m_pMenu->Back ();
        }
        else
        {
            g_pEditor->GetMessageBox ()->Show ( "Invalid data entered. Please enter between one and three floating point numbers separated by spaces.", 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
            g_pElementEdit->m_pInputPage->SetInput ( "" );
        }
    }
}


void CElementEdit::Callback_CheckpointVehicle ( unsigned short usVehicleID )
{
    if ( g_pElementEdit->m_pElement )
    {
        static_cast < CEditorCheckpoint* > ( g_pElementEdit->m_pElement )->SetVehicle ( usVehicleID );

        CModelInfo* pModelInfo = g_pGame->GetModelInfo ( usVehicleID );
        if ( pModelInfo )
        {
            char* szName = pModelInfo->GetNameIfVehicle ();
            if ( szName )
            {
                char szMessage [ 256 ];
                sprintf ( szMessage, "Selected checkpoint will now change the vehicle to '%s'", szName );
                g_pEditor->GetMessageBox ()->Show ( szMessage, 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
            }
        }
    }
}


void CElementEdit::Callback_ClearCheckpointVehicle ( CMenuItem* pItem )
{
    if ( g_pElementEdit->m_pElement )
    {
        static_cast < CEditorCheckpoint* > ( g_pElementEdit->m_pElement )->SetVehicle ( 0 );
        g_pEditor->GetMessageBox ()->Show ( "Selected checkpoint is no longer a vehicle-change checkpoint", 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }
}


void CElementEdit::Callback_CheckpointSize ( CMenuPage* pPage )
{
    CEditorCheckpoint* pCheckpoint = static_cast < CEditorCheckpoint* > ( g_pElementEdit->m_pElement );
    if ( pCheckpoint )
    {
        char szInput [ 256 ] = "";
        pPage->GetInput ( szInput, sizeof ( szInput ) );

        double dSize = atof ( szInput );
        if ( dSize >= 0.05 && dSize <= 3.95 )
        {
            pCheckpoint->SetSize ( static_cast < float > ( dSize * 4.0 ) );

            char szMessage [ 256 ];
            sprintf ( szMessage, "Checkpoint size set to %f", dSize );
            g_pEditor->GetMessageBox ()->Show ( szMessage, 0, 0xAA80FFFF, 0xFF000000, 0.035f );
            g_pElementEdit->m_pMenu->Back ();
        }
        else
        {
            g_pEditor->GetMessageBox ()->Show ( "Invalid size value. Range is 0.05-3.95.", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
        }
    }
}


void CElementEdit::Callback_CheckpointColor ( CMenuPage* pPage )
{
    CEditorCheckpoint* pCheckpoint = static_cast < CEditorCheckpoint* > ( g_pElementEdit->m_pElement );
    if ( pCheckpoint )
    {
        char szInput [ 256 ] = "";
        pPage->GetInput ( szInput, sizeof ( szInput ) );

        char* szRed = strtok ( szInput, " " );
        char* szGreen = strtok ( NULL, " " );
        char* szBlue = strtok ( NULL, " " );
        if ( szRed && szGreen && szBlue )
        {
            int iRed = atoi ( szRed );
            int iGreen = atoi ( szGreen );
            int iBlue = atoi ( szBlue );
            if ( iRed >= 0 && iRed <= 255 && iGreen >= 0 && iGreen <= 255 && iBlue >= 0 && iBlue <= 255 )
            {
                pCheckpoint->SetColor ( iRed, iGreen, iBlue );

                char szMessage [ 256 ];
                sprintf ( szMessage, "Checkpoint color set to %i %i %i", iRed, iGreen, iBlue );
                g_pEditor->GetMessageBox ()->Show ( szMessage, 0, 0xAA80FFFF, 0xFF000000, 0.035f );
                g_pElementEdit->m_pMenu->Back ();
            }
            else
            {
                g_pEditor->GetMessageBox ()->Show ( "The range is 0-255 for each color.", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
            }
        }
        else
        {
            g_pEditor->GetMessageBox ()->Show ( "Invalid RGB value. Syntax is RRR GGG BBB. Red is for example: 255 0 0.", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
        }
    }
}


void CElementEdit::Callback_RespawnTime ( CMenuPage* pPage )
{
    char szInput [ 64 ];
    pPage->GetInput ( szInput, sizeof ( szInput ) );

    unsigned int uiSeconds = atol ( szInput );
    if ( strlen ( szInput ) > 0 && strlen ( szInput ) <= 5 && uiSeconds < 99999 )
    {
        CEditorElement* pElement = g_pElementEdit->m_pElement;
        if ( pElement && pElement->GetType () == ELEMENT_PICKUP )
        {
            static_cast < CEditorPickup* > ( pElement )->SetRespawnTime ( uiSeconds * 1000 );
        }

        char szMessage [ 256 ];
        sprintf ( szMessage, "Selected pickup's respawn time set to '%u' seconds", uiSeconds );
        g_pEditor->GetMessageBox ()->Show ( szMessage, 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
        g_pElementEdit->m_pMenu->Back ();
    }
    else
    {
        g_pEditor->GetMessageBox ()->Show ( "The time you entered is invalid!", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
    }
}


void CElementEdit::Callback_PickupVehicle ( unsigned short usVehicleID )
{
    if ( g_pElementEdit->m_pElement )
    {
        if ( usVehicleID > 0 )
        {
            CPickup* pPickup = static_cast < CEditorPickup* > ( g_pElementEdit->m_pElement )->GetPickup ();
            if ( pPickup && pPickup->GetType () == PICKUP_VEHICLECHANGE )
            {
                static_cast < CVehicleChangePickup* > ( pPickup )->SetVehicle ( usVehicleID );

                CModelInfo* pModelInfo = g_pGame->GetModelInfo ( usVehicleID );
                if ( pModelInfo )
                {
                    char* szName = pModelInfo->GetNameIfVehicle ();
                    if ( szName )
                    {
                        char szMessage [ 256 ];
                        sprintf ( szMessage, "Selected vehicle-change pickup will now change the vehicle to '%s'", szName );
                        g_pEditor->GetMessageBox ()->Show ( szMessage, 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
                    }
                }
            }
        }
    }
}


void CElementEdit::DrawTasks ( void )
{
    CTaskManager* pTaskManager = static_cast < CClientCivilian* > ( m_pElement->GetEntity () )->GetGameCivilian ()->GetPedIntelligence ()->GetTaskManager ();

    char szPrimary [ 255 ] = "";
    {
        CTask* pDefault = pTaskManager->GetTask ( 4 );
        CTask* pPrimary = pTaskManager->GetTask ( 3 );
        CTask* pEventNonTemp = pTaskManager->GetTask ( 2 );
        CTask* pEventTemp = pTaskManager->GetTask ( 1 );
        CTask* pPhysical = pTaskManager->GetTask ( 0 );

        int iDefault = 0;
        int iPrimary = 0;
        int iEventNonTemp = 0;
        int iEventTemp = 0;
        int iPhysical = 0;

        char szNone [ 50 ] = "";
        const char* szDefault = szNone;
        const char* szPrimaryName = szNone;
        const char* szEventNonTemp = szNone;
        const char* szEventTemp = szNone;
        const char* szPhysical = szNone;

        if ( pDefault )
        {
            szDefault = pDefault->GetTaskName ();
            iDefault = pDefault->GetTaskType ();
        }

        if ( pPrimary )
        {
            szPrimaryName = pPrimary->GetTaskName ();
            iPrimary = pPrimary->GetTaskType ();
        }

        if ( pEventNonTemp )
        {
            szEventNonTemp = pEventNonTemp->GetTaskName ();
            iEventNonTemp = pEventNonTemp->GetTaskType ();
        }

        if ( pEventTemp )
        {
            szEventTemp = pEventTemp->GetTaskName ();
            iEventTemp = pEventTemp->GetTaskType ();
        }

        if ( pPhysical )
        {
            szPhysical = pPhysical->GetTaskName ();
            iPhysical = pPhysical->GetTaskType ();
        }

        sprintf ( szPrimary, "Tasks:\nDefault: %s (%d)\nPrimary: %s (%d)\nEvent Response Non-Temp: %s (%d)\nEvent Response Temp: %s (%d)\nPhysical Response: %s (%d)\n",
                  szDefault, iDefault, szPrimaryName, iPrimary, szEventNonTemp, iEventNonTemp, szEventTemp, iEventTemp, szPhysical, iPhysical );
    }

    char szSecondary [ 255 ] = "";
    {
        CTask* pAttack = pTaskManager->GetTaskSecondary ( 0 );
        CTask* pDuck = pTaskManager->GetTaskSecondary ( 1 );
        CTask* pSay = pTaskManager->GetTaskSecondary ( 2 );
        CTask* pFacial = pTaskManager->GetTaskSecondary ( 3 );
        CTask* pPartialAnim = pTaskManager->GetTaskSecondary ( 4 );
        CTask* pIK = pTaskManager->GetTaskSecondary ( 5 );

        int iAttack = 0;
        int iDuck = 0;
        int iSay = 0;
        int iFacial = 0;
        int iPartialAnim = 0;
        int iIK = 0;

        char szNone [ 50 ] = "";
        const char* szAttack = szNone;
        const char* szSay = szNone;
        const char* szFacial = szNone;
        const char* szPartialAnim = szNone;
        const char* szIK = szNone;

        // The name of the duck task ends up in the variable for the attack task
        if ( pAttack )
        {
            szAttack = pAttack->GetTaskName ();
            iAttack = pAttack->GetTaskType ();
        }

        if ( pDuck )
        {
            szAttack = pDuck->GetTaskName ();
            iDuck = pDuck->GetTaskType ();
        }

        if ( pSay )
        {
            szSay = pSay->GetTaskName ();
            iSay = pSay->GetTaskType ();
        }

        if ( pFacial )
        {
            szFacial = pFacial->GetTaskName ();
            iFacial = pFacial->GetTaskType ();
        }

        if ( pPartialAnim )
        {
            szPartialAnim = pPartialAnim->GetTaskName ();
            iPartialAnim = pPartialAnim->GetTaskType ();
        }

        if ( pIK )
        {
            szIK = pIK->GetTaskName ();
            iIK = pIK->GetTaskType ();
        }

        sprintf ( szSecondary, "Secondary Tasks:\nAttack: %s (%d)\nDuck: %s (%d)\nSay: %s (%d)\nFacial Complex: %s (%d)\nPartial Anim: %s (%d)\nIK: %s (%d)",
                  szAttack, iAttack, szAttack, iDuck, szSay, iSay, szFacial, iFacial, szPartialAnim, iPartialAnim, szIK, iIK );
    }

    g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( m_fTabLeft + 10.0f ),
                                        static_cast < int > ( m_fTabTop + 5.0f ),
                                        static_cast < int > ( m_fWidth * 0.5f + m_fTabLeft ),
                                        static_cast < int > ( m_fHeight ),
                                        ulTextColors [ TAB_TASKS ], szPrimary, 1.0f, 0 );

    g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( m_fWidth * 0.5f + m_fTabLeft ),
                                        static_cast < int > ( m_fTabTop + 5.0f ),
                                        static_cast < int > ( m_fWidth - m_fWidth * 0.06 ),
                                        static_cast < int > ( m_fHeight ),
                                        ulTextColors [ TAB_TASKS ], szSecondary, 1.0f, 0 );
}


void CElementEdit::DrawLocation ( void )
{
    CClientCivilian* pCivilian = static_cast < CClientCivilian* > ( m_pElement->GetEntity () );

    CVector vecPosition;
    CVector vecTurnSpeed;
    CVector vecMoveSpeed;
    pCivilian->GetPosition ( vecPosition );
    pCivilian->GetMoveSpeed ( vecMoveSpeed );
    pCivilian->GetTurnSpeed ( vecTurnSpeed );

    char szText [ 256 ];
    sprintf ( szText, "Position: %f  %f  %f\nMove Speed: %f  %f  %f\nTurn Speed: %f  %f  %f",
              vecPosition.fX, vecPosition.fY, vecPosition.fZ,
              vecMoveSpeed.fX, vecMoveSpeed.fY, vecMoveSpeed.fZ,
              vecTurnSpeed.fX, vecTurnSpeed.fY, vecTurnSpeed.fZ );

    g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( m_fTabLeft + 10.0f ),
                                        static_cast < int > ( m_fTabTop + 5.0f ),
                                        static_cast < int > ( m_fWidth - 10.0f ),
                                        static_cast < int > ( m_fHeight ),
                                        ulTextColors [ TAB_LOCATION ], szText, 1.0f, 0 );
}


void CElementEdit::DrawWanderTask ( CTaskComplexWander* pTask )
{
    int iWanderType = pTask->GetWanderType ();
    CNodeAddress* pNextNode = pTask->GetNextNode ();
    CNodeAddress* pLastNode = pTask->GetLastNode ();

    char szType [ 256 ];
    switch ( iWanderType )
    {
        case 0:
            sprintf ( szType, "Standard" );
            break;
        case 1:
            sprintf ( szType, "Cop" );
            break;
        case 2:
            sprintf ( szType, "Medic" );
            break;
        case 3:
            sprintf ( szType, "Criminal" );
            break;
        case 4:
            sprintf ( szType, "Gang" );
            break;
        case 5:
            sprintf ( szType, "Shop" );
            break;
        case 6:
            sprintf ( szType, "Flee" );
            break;
        case 7:
            sprintf ( szType, "Prostitute" );
            break;
    }

    char szText [ 256 ];
    sprintf ( szText, "Wander Type: %s\nTarget Node: %d:%d\nLast Node: %d:%d", szType, pNextNode->sRegion, pNextNode->sIndex, pLastNode->sRegion, pLastNode->sIndex );

    g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( m_fTabLeft + 10.0f ),
                                        static_cast < int > ( m_fTabTop + 5.0f ),
                                        static_cast < int > ( m_fWidth - 10.0f ),
                                        static_cast < int > ( m_fHeight ),
                                        ulTextColors [ TAB_DEFAULT_TASK ], szText, 1.0f, 0 );
}
