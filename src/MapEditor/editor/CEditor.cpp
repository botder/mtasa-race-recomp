#include "StdInc.h"

static HWND hGameWindow = NULL;


void CEditor::CreateMenus ( void )
{
    m_pMenu = m_pMenuManager->Create ();
    m_pMenu->SetPosition ( CVector2D ( 0.03f, 0.005f ) );

    m_pMainPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pMainPage->SetTitle ( "Main Menu" );
    m_pMainPage->SetEscapeCallback ( Callback_EscapeMain );
    m_pMenu->SetPage ( m_pMainPage );
    m_pNewRacePage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_INPUT );
    m_pNewRacePage->SetTitle ( "New race" );
    m_pOverwriteNewPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pEditorPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pEditorPage->SetTitle ( "Editor" );
    m_pEditorPage->SetEscapeCallback ( Callback_EscapeEditor );
    m_pAddElementPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pAddElementPage->SetTitle ( "Add element" );
    m_pTestRacePage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pTestRacePage->SetTitle ( "Test race" );
    m_pTestRacePage->SetSelectCallback ( Callback_SelectTest );
    m_pAddPickupPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pAddPickupPage->SetTitle ( "Add pickup" );
    m_pObjectsPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pObjectsPage->SetTitle ( "Objects" );
    m_pEditObjectPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pEditObjectPage->SetTitle ( "Edit object" );
    m_pSaveAsPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_INPUT );
    m_pSaveAsPage->SetTitle ( "Save as..." );
    m_pOverwriteSavePage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pModelPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pModelPage->SetTitle ( "Choose Model" );
    m_pModelGroupPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pModelGroupPage->SetEscapeCallback ( Callback_EscapeModelGroup );
    m_pModelGroupPage->SetTitle ( "Choose Model Group" );
    m_pVehicleGroupPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pVehicleGroupPage->SetTitle ( "Choose Vehicle Group" );
    m_pSaveFirstPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pSaveFirstPage->SetTitle ( "Do you want to save your race first? " );
    m_pModelIDPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_INPUT );
    m_pModelIDPage->SetTitle ( "Choose by model ID" );
    m_pRaceSettingsPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pRaceSettingsPage->SetTitle ( "Race Settings" );
    m_pWeatherPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pWeatherPage->SetTitle ( "Set weather" );
    m_pWeatherPage->SetSelectCallback ( Callback_SelectWeather );
    m_pWeatherPage->SetEscapeCallback ( Callback_EscapeWeather );
    m_pMetaPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pMetaPage->SetTitle ( "Set META info" );
    m_pMetaInputPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_INPUT );
    m_pTimePage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_INPUT );
    m_pTimePage->SetTitle ( "Set Time" );
    m_pTimePage->SetDescription ( "Enter the time you wish the race to start at in the format HH MM" );
    m_pTimePage->SetInputCallback ( Callback_Time );
    m_pStartingVehiclePage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pStartingVehiclePage->SetTitle ( "Set starting vehicle" );
    m_pVehicleIDPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_INPUT );
    m_pVehicleIDPage->SetTitle ( "Choose by model ID" );
    m_pVehicleIDPage->SetDescription ( "Enter the vehicle ID you want as starting vehicle" );
    m_pVehicleIDPage->SetIntegerInput ( true );
    m_pVehicleIDPage->SetInputCallback ( Callback_VehicleID );

    CMenuItem* pItem;
    pItem = m_pMainPage->AddItem ( Callback_NewRace );
    pItem->SetText ( "New race" );
    pItem = m_pMainPage->AddItem ( Callback_LoadRace );
    pItem->SetText ( "Load race" );
    pItem = m_pMainPage->AddItem ( Callback_Exit );
    pItem->SetText ( "Exit map editor" );

    pItem = m_pOverwriteNewPage->AddItem ( Callback_OverwriteNew );
    pItem->SetText ( "Yes" );
    pItem = m_pOverwriteNewPage->AddItem ( Callback_Back );
    pItem->SetText ( "No" );

    pItem = m_pOverwriteSavePage->AddItem ( Callback_OverwriteSave );
    pItem->SetText ( "Yes" );
    pItem = m_pOverwriteSavePage->AddItem ( Callback_Back );
    pItem->SetText ( "No" );

    pItem = m_pEditorPage->AddItem ( Callback_AddElement );
    pItem->SetText ( "Add element" );
    pItem = m_pEditorPage->AddItem ( Callback_ElementList );
    pItem->SetText ( "Element list" );
    pItem = m_pEditorPage->AddItem ( Callback_CheckpointOrder );
    pItem->SetText ( "Checkpoint order" );
    pItem = m_pEditorPage->AddItem ( Callback_TestRace );
    pItem->SetText ( "Test race" );
    pItem = m_pEditorPage->AddItem ( Callback_RaceSettings );
    pItem->SetText ( "Race settings" );
    pItem = m_pEditorPage->AddItem ( Callback_Save );
    pItem->SetText ( "Save" );
    pItem = m_pEditorPage->AddItem ( Callback_SaveAs );
    pItem->SetText ( "Save As..." );
    pItem = m_pEditorPage->AddItem ( Callback_UnloadRace );
    pItem->SetText ( "Unload race" );

    pItem = m_pRaceSettingsPage->AddItem ( Callback_StartingVehicle );
    pItem->SetText ( "Set starting vehicle" );
    pItem = m_pRaceSettingsPage->AddItem ( Callback_SetRespawnMode );
    pItem->SetText ( "Set respawn mode" );
    pItem = m_pRaceSettingsPage->AddItem ( Callback_SetRespawnTime );
    pItem->SetText ( "Set respawn time" );
    pItem = m_pRaceSettingsPage->AddItem ( Callback_SetDuration );
    pItem->SetText ( "Set max map duration" );
    pItem = m_pRaceSettingsPage->AddItem ( Callback_ShowTime );
    pItem->SetText ( "Set start time" );
    pItem = m_pRaceSettingsPage->AddItem ( Callback_ShowWeather );
    pItem->SetText ( "Set weather" );
    pItem = m_pRaceSettingsPage->AddItem ( Callback_ShowMeta );
    pItem->SetText ( "Set meta data" );

    pItem = m_pWeatherPage->AddItem ( Callback_Weather );
    pItem->SetText ( "Sunny" );
    pItem->SetData ( reinterpret_cast < void* > ( 0 ) );
    pItem = m_pWeatherPage->AddItem ( Callback_Weather );
    pItem->SetText ( "Slightly cloudy" );
    pItem->SetData ( reinterpret_cast < void* > ( 1 ) );
    pItem = m_pWeatherPage->AddItem ( Callback_Weather );
    pItem->SetText ( "Cloudy" );
    pItem->SetData ( reinterpret_cast < void* > ( 2 ) );
    pItem = m_pWeatherPage->AddItem ( Callback_Weather );
    pItem->SetText ( "Very cloudy" );
    pItem->SetData ( reinterpret_cast < void* > ( 3 ) );
    pItem = m_pWeatherPage->AddItem ( Callback_Weather );
    pItem->SetText ( "Grey clouds" );
    pItem->SetData ( reinterpret_cast < void* > ( 4 ) );
    pItem = m_pWeatherPage->AddItem ( Callback_Weather );
    pItem->SetText ( "Big clouds" );
    pItem->SetData ( reinterpret_cast < void* > ( 5 ) );
    pItem = m_pWeatherPage->AddItem ( Callback_Weather );
    pItem->SetText ( "Yellow sky" );
    pItem->SetData ( reinterpret_cast < void* > ( 6 ) );
    pItem = m_pWeatherPage->AddItem ( Callback_Weather );
    pItem->SetText ( "Grey fog" );
    pItem->SetData ( reinterpret_cast < void* > ( 7 ) );
    pItem = m_pWeatherPage->AddItem ( Callback_Weather );
    pItem->SetText ( "Thunderstorm" );
    pItem->SetData ( reinterpret_cast < void* > ( 8 ) );
    pItem = m_pWeatherPage->AddItem ( Callback_Weather );
    pItem->SetText ( "Fog" );
    pItem->SetData ( reinterpret_cast < void* > ( 9 ) );

    pItem = m_pStartingVehiclePage->AddItem ( Callback_ChooseVehicleID );
    pItem->SetText ( "Choose by vehicle ID" );
    pItem = m_pStartingVehiclePage->AddItem ( Callback_BrowseVehicle );
    pItem->SetText ( "Browse..." );

    pItem = m_pMetaPage->AddItem ( Callback_SetAuthor );
    pItem->SetText ( "Set author" );
    pItem = m_pMetaPage->AddItem ( Callback_SetDescription );
    pItem->SetText ( "Set description" );

    m_pTestAgainItem = m_pTestRacePage->AddItem ( Callback_TestAgain );
    m_pTestAgainItem->SetText ( "Test again [Disabled]" );
    m_pTestFromStartItem = m_pTestRacePage->AddItem ( Callback_TestFromStart );
    m_pTestFromStartItem->SetText ( "Test from start [F5]" );
    pItem = m_pTestRacePage->AddItem ( Callback_TestCustomVehicle );
    pItem->SetText ( "Test from start with custom vehicle" );
    pItem = m_pTestRacePage->AddItem ( Callback_TestFromPosition );
    pItem->SetText ( "Test from custom position" );
    pItem = m_pTestRacePage->AddItem ( Callback_TestFromPositionVehicle );
    pItem->SetText ( "Test from custom position and vehicle" );

    pItem = m_pAddElementPage->AddItem ( Callback_CreateSpawnpoint );
    pItem->SetText ( "Create spawnpoints" );
    pItem = m_pAddElementPage->AddItem ( Callback_CreateCheckpoint );
    pItem->SetText ( "Create checkpoints" );
    pItem = m_pAddElementPage->AddItem ( Callback_CreatePickup );
    pItem->SetText ( "Create pickups" );
    pItem = m_pAddElementPage->AddItem ( Callback_CreateObject );
    pItem->SetText ( "Create objects" );

    pItem = m_pModelPage->AddItem ( Callback_ChooseModelID );
    pItem->SetText ( "Choose by model ID" );
    pItem = m_pModelPage->AddItem ( Callback_ModelDirectory );
    pItem->SetText ( "Browse..." );

    char szPath [ 260 ] = "";
    _snprintf ( szPath, 260, "%s\\objects", m_szModPath );
    pItem->SetString ( szPath );

    pItem = m_pAddPickupPage->AddItem ( Callback_CreateVehicleChangePickup );
    pItem->SetText ( "Vehicle-change pickup" );
    pItem = m_pAddPickupPage->AddItem ( Callback_CreateNitroPickup );
    pItem->SetText ( "Nitro pickup" );
    pItem = m_pAddPickupPage->AddItem ( Callback_CreateRepairPickup );
    pItem->SetText ( "Repair pickup" );

    pItem = m_pObjectsPage->AddItem ( Callback_ListAll );
    pItem->SetText ( "Show all" );
    pItem = m_pObjectsPage->AddItem ( Callback_ListCheckpoints );
    pItem->SetText ( "List checkpoints only" );
    pItem = m_pObjectsPage->AddItem ( Callback_ListObjects );
    pItem->SetText ( "List objects only" );
    pItem = m_pObjectsPage->AddItem ( Callback_ListPickups );
    pItem->SetText ( "List pickups only" );
    pItem = m_pObjectsPage->AddItem ( Callback_ListSpawnpoints );
    pItem->SetText ( "List spawnpoints only" );

    pItem = m_pEditObjectPage->AddItem ( Callback_None );
    pItem->SetText ( "Move" );
    pItem = m_pEditObjectPage->AddItem ( Callback_None );
    pItem->SetText ( "Rotate" );
    pItem = m_pEditObjectPage->AddItem ( Callback_None );
    pItem->SetText ( "Change model" );
    pItem = m_pEditObjectPage->AddItem ( Callback_None );
    pItem->SetText ( "OK" );

    pItem = m_pSaveFirstPage->AddItem ( Callback_UnloadSave );
    pItem->SetText ( "Yes" );
    pItem = m_pSaveFirstPage->AddItem ( Callback_UnloadNoSave );
    pItem->SetText ( "No" );
    pItem = m_pSaveFirstPage->AddItem ( Callback_Back );
    pItem->SetText ( "Cancel" );
}


CEditor::CEditor ( void )
{
    m_bStarted = false;

    if ( !g_pCore->GetModInstallRoot ( "editor", m_szModPath, 260 ) )
    {
        g_pCore->GetConsole ()->Echo ( "Could not find mod install path, cannot startup. To fix this problem, please reinstall." );
        g_pCore->GetConsole ()->Show ();
        g_pCore->GetModManager ()->RequestUnload ();
    }

    g_pKeyBinds->SetHandler ( KeyBindsHandler, true );
    g_pMultiplayer->DisableEnterExitVehicleKey ( true );

    m_pManager = new CClientManager;
    m_pCheckpointManager = m_pManager->GetCheckpointManager ();
    m_pPlayerManager = m_pManager->GetPlayerManager ();
    m_pRadarMarkerManager = m_pManager->GetRadarMarkerManager ();
    m_pVehicleManager = m_pManager->GetVehicleManager ();

    m_pMenuManager = new CMenuManager ( m_pManager );
    CreateMenus ();

    m_pPickupManager = new CPickupManager ( m_pManager );
    m_pObjectBrowser = new CObjectBrowser ( m_pManager );
    m_pMessageBox = new CMessageBox;
    m_pRaceEditor = new CRaceEditor ( this, m_pManager, m_pMenuManager, m_pMenu );
    m_pMapFiles = new CMapFiles ( m_pManager, m_pRaceEditor->GetData (), m_pMenu );
    m_pElementList = new CElementList ( m_pManager, m_pRaceEditor->GetData (), m_pMenu );
    m_pCheckpointOrder = new CCheckpointOrder ( m_pManager, m_pMenu, m_pRaceEditor->GetData () );

    char szScreenshots [ 260 ];
    _snprintf ( szScreenshots, 260, "%s\\screenshots", m_szModPath );
    m_pScreenshot = new CClientScreenshot ( szScreenshots, false, m_pManager->GetTextDisplayManager () );

    g_pMultiplayer->DisableHeatHazeEffect ( true );
    g_pCore->SetMessageProcessor ( MessageHandler );
    m_bDebug = false;
}


void CEditor::DestroyMenus ( void )
{
    if ( m_pSaveFirstPage )
    {
        delete m_pSaveFirstPage;
    }

    if ( m_pOverwriteSavePage )
    {
        delete m_pOverwriteSavePage;
    }

    if ( m_pSaveAsPage )
    {
        delete m_pSaveAsPage;
    }

    if ( m_pEditObjectPage )
    {
        delete m_pEditObjectPage;
    }

    if ( m_pObjectsPage )
    {
        delete m_pObjectsPage;
    }

    if ( m_pAddPickupPage )
    {
        delete m_pAddPickupPage;
    }

    if ( m_pAddElementPage )
    {
        delete m_pAddElementPage;
    }

    if ( m_pEditorPage )
    {
        delete m_pEditorPage;
    }

    if ( m_pOverwriteNewPage )
    {
        delete m_pOverwriteNewPage;
    }

    if ( m_pNewRacePage )
    {
        delete m_pNewRacePage;
    }

    if ( m_pModelPage )
    {
        delete m_pModelPage;
    }

    if ( m_pModelGroupPage )
    {
        delete m_pModelGroupPage;
    }

    if ( m_pVehicleGroupPage )
    {
        delete m_pVehicleGroupPage;
    }

    if ( m_pModelIDPage )
    {
        delete m_pModelIDPage;
    }

    if ( m_pTestRacePage )
    {
        delete m_pTestRacePage;
    }

    if ( m_pRaceSettingsPage )
    {
        delete m_pRaceSettingsPage;
    }

    if ( m_pMetaInputPage )
    {
        delete m_pMetaInputPage;
    }

    if ( m_pMetaPage )
    {
        delete m_pMetaPage;
    }

    if ( m_pWeatherPage )
    {
        delete m_pWeatherPage;
    }

    if ( m_pTimePage )
    {
        delete m_pTimePage;
    }

    if ( m_pVehicleIDPage )
    {
        delete m_pVehicleIDPage;
    }

    if ( m_pStartingVehiclePage )
    {
        delete m_pStartingVehiclePage;
    }

    if ( m_pMainPage )
    {
        delete m_pMainPage;
    }
}


void CEditor::Callback_NewRace ( CMenuItem* pItem )
{
    g_pEditor->m_pNewRacePage->SetDescription ( "Enter a filename:" );
    g_pEditor->m_pNewRacePage->SetIntegerInput ( false );
    g_pEditor->m_pNewRacePage->SetInput ( NULL );
    g_pEditor->m_pNewRacePage->SetInputCallback ( Callback_NewRaceInput );
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pNewRacePage );
}


void CEditor::Callback_SetDescription ( CMenuItem* pItem )
{
    g_pEditor->m_pMetaInputPage->SetInputCallback ( Callback_Description );
    g_pEditor->m_pMetaInputPage->SetTitle ( "Set description" );
    g_pEditor->m_pMetaInputPage->SetDescription ( "Enter the new race description:" );
    g_pEditor->m_pMetaInputPage->SetInput ( "" );
    g_pEditor->m_pMetaInputPage->SetIntegerInput ( false );
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pMetaInputPage );
}


void CEditor::Callback_SetAuthor ( CMenuItem* pItem )
{
    g_pEditor->m_pMetaInputPage->SetInputCallback ( Callback_Author );
    g_pEditor->m_pMetaInputPage->SetTitle ( "Set author" );
    g_pEditor->m_pMetaInputPage->SetDescription ( "Enter the new race author:" );
    g_pEditor->m_pMetaInputPage->SetInput ( "" );
    g_pEditor->m_pMetaInputPage->SetIntegerInput ( false );
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pMetaInputPage );
}


void CEditor::Callback_BrowseVehicle ( CMenuItem* pItem )
{
    g_pEditor->ShowVehicleGroups ( g_pEditor->m_pMenu, Callback_SetVehicle );
}


void CEditor::Callback_SetRespawnMode ( CMenuItem* pItem )
{
    char szMode [ 36 ];
    switch ( g_pEditor->m_pRaceEditor->GetData ()->GetRespawn () )
    {
        case RESPAWN_NONE:
            strcpy ( szMode, "none" );
            break;
        case RESPAWN_TIMELIMIT:
            strcpy ( szMode, "timelimit" );
            break;
        case RESPAWN_WAVES:
            strcpy ( szMode, "waves" );
            break;
        default:
            strcpy ( szMode, "timelimit" );
            break;
    }

    g_pEditor->m_pMetaInputPage->SetInputCallback ( Callback_RespawnMode );
    g_pEditor->m_pMetaInputPage->SetTitle ( "Set respawn mode" );
    g_pEditor->m_pMetaInputPage->SetDescription ( "Enter the new respawn mode ('none' 'timelimit' or 'waves'):" );
    g_pEditor->m_pMetaInputPage->SetInput ( szMode );
    g_pEditor->m_pMetaInputPage->SetIntegerInput ( false );
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pMetaInputPage );
}


void CEditor::Callback_SetRespawnTime ( CMenuItem* pItem )
{
    char szInput [ 36 ];
    g_pEditor->m_pMetaInputPage->SetInputCallback ( Callback_RespawnTime );
    g_pEditor->m_pMetaInputPage->SetTitle ( "Set respawn time" );
    g_pEditor->m_pMetaInputPage->SetDescription ( "Enter the new respawn time (seconds):" );
    g_pEditor->m_pMetaInputPage->SetInput ( ltoa ( g_pEditor->m_pRaceEditor->GetData ()->GetRespawnTime () / 1000, szInput, 10 ) );
    g_pEditor->m_pMetaInputPage->SetIntegerInput ( true );
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pMetaInputPage );
}


void CEditor::Callback_SetDuration ( CMenuItem* pItem )
{
    char szInput [ 36 ];
    g_pEditor->m_pMetaInputPage->SetInputCallback ( Callback_Duration );
    g_pEditor->m_pMetaInputPage->SetTitle ( "Set max map duration" );
    g_pEditor->m_pMetaInputPage->SetDescription ( "Enter the new max map duration (seconds):" );
    g_pEditor->m_pMetaInputPage->SetInput ( ltoa ( g_pEditor->m_pRaceEditor->GetData ()->GetDuration () / 1000, szInput, 10 ) );
    g_pEditor->m_pMetaInputPage->SetIntegerInput ( true );
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pMetaInputPage );
}


void CEditor::Callback_TestCustomVehicle ( CMenuItem* pItem )
{
    g_pEditor->ShowVehicleGroups ( g_pEditor->m_pMenu, Callback_TestVehicle );
}


void CEditor::Callback_TestFromPositionVehicle ( CMenuItem* pItem )
{
    CVector* pvecTarget = g_pEditor->m_pRaceEditor->GetCamera ()->GetTarget ();
    if ( pvecTarget->fX == 0 && pvecTarget->fY == 0 && pvecTarget->fZ == 0 )
    {
        g_pEditor->m_pMessageBox->Show ( "Aim the cursor at a point on the ground where you wish to start the race from", 50000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }
    else
    {
        g_pEditor->m_iTestRotation = static_cast < int > ( g_pEditor->m_pManager->GetCamera ()->GetCameraRotation () + 180.0f );
        g_pEditor->ShowVehicleGroups ( g_pEditor->m_pMenu, Callback_TestPositionVehicle );
    }
}


void CEditor::Callback_SaveAs ( CMenuItem* pItem )
{
    g_pEditor->m_pSaveAsPage->SetDescription ( "Enter a filename:" );
    g_pEditor->m_pSaveAsPage->SetIntegerInput ( false );
    g_pEditor->m_pSaveAsPage->SetInput ( NULL );
    g_pEditor->m_pSaveAsPage->SetInputCallback ( Callback_SaveAsInput );
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pSaveAsPage );
}


void CEditor::Callback_UnloadRace ( CMenuItem* pItem )
{
    if ( g_pEditor->m_pRaceEditor->IsModified () )
    {
        g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pSaveFirstPage );
    }
    else
    {
        Callback_UnloadNoSave ( pItem );
    }
}


void CEditor::Callback_EscapeEditor ( CMenuPage* pPage )
{
    if ( g_pEditor->m_pRaceEditor->IsModified () )
    {
        g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pSaveFirstPage );
        g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pSaveFirstPage );
    }
    else
    {
        Callback_UnloadNoSave ( NULL );
    }
}


void CEditor::Callback_ChooseModelID ( CMenuItem* pItem )
{
    g_pEditor->m_pModelIDPage->SetDescription ( "Enter a model ID to use:" );
    g_pEditor->m_pModelIDPage->SetIntegerInput ( true );
    g_pEditor->m_pModelIDPage->SetInput ( NULL );
    g_pEditor->m_pModelIDPage->SetInputCallback ( Callback_ModelID );
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pModelIDPage );
}


void CEditor::ShowModelGroups ( const char* szPath )
{
    char szFilename [ 260 ] = "";
    char szName [ 260 ] = "";
    sprintf ( szFilename, "%s\\*.*", szPath );

    WIN32_FIND_DATA FindData;
    HANDLE hFind = FindFirstFile ( szFilename, &FindData );
    if ( hFind != INVALID_HANDLE_VALUE )
    {
        g_pEditor->m_pModelGroupPage->DeleteAll ();
        m_pModelGroupPage->SetString ( szPath );

        do
        {
            if ( FindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY )
            {
                if ( strcmp ( FindData.cFileName, ".." ) != 0 && strcmp ( FindData.cFileName, "." ) != 0 )
                {
                    CMenuItem* pItem = g_pEditor->m_pModelGroupPage->AddItem ( Callback_ModelDirectory );
                    sprintf ( szFilename, "%s >>", FindData.cFileName );
                    pItem->SetText ( szFilename );
                    sprintf ( szFilename, "%s\\%s", szPath, FindData.cFileName );
                    pItem->SetString ( szFilename );
                }
            }
            else
            {
                char szExtension [ 12 ];
                strcpy ( szExtension, strupr ( FindData.cFileName + strlen ( FindData.cFileName ) - 7 ) );
                if ( strcmp ( szExtension, ".MODELS" ) == 0 )
                {
                    sprintf ( szFilename, "%s\\%s", szPath, FindData.cFileName );

                    FILE* pFile = fopen ( szFilename, "rb" );
                    if ( pFile )
                    {
                        fseek ( pFile, 0, SEEK_END );
                        long lSize = ftell ( pFile );
                        fclose ( pFile );

                        if ( lSize != 0 )
                        {
                            CMenuItem* pItem = g_pEditor->m_pModelGroupPage->AddItem ( Callback_ModelGroup );

                            for ( int i = strlen ( FindData.cFileName ); i >= 0; i-- )
                            {
                                if ( FindData.cFileName [ i ] == '.' )
                                {
                                    memcpy ( szName, FindData.cFileName, i );
                                    szName [ i ] = 0;
                                    break;
                                }
                            }

                            pItem->SetText ( szName );
                            pItem->SetString ( szFilename );
                        }
                    }
                    else
                    {
                        g_pEditor->m_pMessageBox->Show ( "Couldn't open model file!", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
                    }
                }
            }
        }
        while ( FindNextFile ( hFind, &FindData ) );

        FindClose ( hFind );
    }

    g_pEditor->m_pBrowserMenu = g_pEditor->m_pMenu;
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pModelGroupPage );
}


void CEditor::Callback_UnloadSave ( CMenuItem* pItem )
{
    g_pEditor->GetMapFiles ()->SaveCurrent ();
    Callback_UnloadNoSave ( pItem );
}


CEditor::~CEditor ( void )
{
    if ( g_pKeyBinds )
    {
        g_pKeyBinds->SetHandler ( NULL, true );
        g_pKeyBinds->Unknown08 ();
    }

    g_pCore->SetMessageProcessor ( NULL );

    if ( m_pCheckpointOrder )
    {
        delete m_pCheckpointOrder;
    }

    if ( m_pElementList )
    {
        delete m_pElementList;
    }

    if ( m_pMapFiles )
    {
        delete m_pMapFiles;
    }

    if ( m_pRaceEditor )
    {
        delete m_pRaceEditor;
    }

    if ( m_pMessageBox )
    {
        delete m_pMessageBox;
    }

    if ( m_pObjectBrowser )
    {
        delete m_pObjectBrowser;
    }

    if ( m_pPickupManager )
    {
        delete m_pPickupManager;
    }

    delete m_pScreenshot;

    DestroyMenus ();

    if ( m_pMenuManager )
    {
        delete m_pMenuManager;
    }

    if ( m_pManager )
    {
        delete m_pManager;
    }
}


void CEditor::Callback_EscapeModelGroup ( CMenuPage* pPage )
{
    const char* szString = pPage->GetString ();
    if ( szString )
    {
        char szObjects [ 260 ] = "";
        _snprintf ( szObjects, 260, "%s\\objects", g_pEditor->m_szModPath );

        if ( strcmp ( szString, szObjects ) != 0 )
        {
            // Go to the directory above
            char szPath [ 260 ] = "";
            strncpy ( szPath, szString, strrchr ( szString, '\\' ) - szString );
            g_pEditor->ShowModelGroups ( szPath );
        }
    }
}


void CEditor::Callback_None ( CMenuItem* pItem )
{
}


bool CEditor::KeyBindsHandler ( void )
{
    return false;
}


void CEditor::Render ( void )
{
    if ( m_bStarted )
    {
        m_pRaceEditor->Render ();
        m_pObjectBrowser->Render ();
    }
}


void CEditor::PreFrame ( void )
{
}


void CEditor::HandleException ( CExceptionInformation* pExceptionInformation )
{
}


void CEditor::Start ( void )
{
    g_pCore->HideMainMenu ();
    g_pGame->UnknownA0 ( false );
    g_pGame->Pause ( false );

    CHud* pHud = g_pGame->GetHud ();
    pHud->DisableAmmo ( true );
    pHud->DisableArmour ( true );
    pHud->DisableBreath ( true );
    pHud->DisableHealth ( true );
    pHud->DisableHelpText ( true );
    pHud->DisableMoney ( true );
    pHud->DisableVitalStats ( true );
    pHud->DisableWeaponIcon ( true );

    CClientPlayer* pPlayer = new CClientPlayer ( m_pManager, 0, true );
    CClientPlayerModel* pModel = pPlayer->GetModel ();
    if ( pModel )
    {
        pModel->GetGamePlayer ()->SetCantBeKnockedOffBike ( 1 );
    }

    g_pGame->GetPlayerInfo ()->GetWanted ()->SetMaximumWantedLevel ( 0 );
    g_pGame->GetPlayerInfo ()->GetWanted ()->SetWantedLevel ( 0 );

    g_pGame->GetPathFind ()->SwitchRoadsOffInArea ( &CVector ( -100000.0f, -100000.0f, -100000.0f ), &CVector ( 100000.0f, 100000.0f, 100000.0f ), false );
    g_pGame->GetPathFind ()->SwitchPedRoadsOffInArea ( &CVector ( -100000.0f, -100000.0f, -100000.0f ), &CVector ( 100000.0f, 100000.0f, 100000.0f ), false );
    g_pGame->GetPathFind ()->SetPedDensity ( 0 );
    g_pGame->GetPathFind ()->SetVehicleDensity ( 0 );

    g_pMultiplayer->DisableZoneNames ( true );
    g_pMultiplayer->DisableBirds ( true );
    g_pMultiplayer->DisableClouds ( true );

    g_pGame->GetCamera ()->RestoreWithJumpCut ();

    m_pManager->SetModelNames ( g_pCore->GetModelManager () );
    m_pManager->SetModelObjects ( g_pCore->GetModelObjectManager () );

    m_pRaceEditor->Enable ();

    char szModels [ 260 ] = "";
    char szFilename [ 260 ] = "";
    _snprintf ( szModels, 260, "%s\\models", g_pEditor->m_szModPath );

    _snprintf ( szFilename, 260, "%s\\carchange.x", szModels );
    m_pManager->GetModelNames ()->Load ( szFilename, "carchange" );
    _snprintf ( szFilename, 260, "%s\\nitro.x", szModels );
    m_pManager->GetModelNames ()->Load ( szFilename, "nitro" );
    _snprintf ( szFilename, 260, "%s\\repair.x", szModels );
    m_pManager->GetModelNames ()->Load ( szFilename, "repair" );

    m_bStarted = true;

    g_pGame->Get3DMarkers ()->CreateMarker ( 87654, 5, &CVector (), 1.0f, 0.2f );
}


void CEditor::Callback_LoadRace ( CMenuItem* pItem )
{
    g_pEditor->GetMapFiles ()->List ();
}


void CEditor::Callback_Exit ( CMenuItem* pItem )
{
    g_pCore->GetModManager ()->RequestUnload ();
}


void CEditor::Callback_EscapeMain ( CMenuPage* pPage )
{
    g_pCore->GetModManager ()->RequestUnload ();
}


void CEditor::Callback_NewRaceInput ( CMenuPage* pPage )
{
    char szFilename [ 134 ] = "";
    pPage->GetInput ( szFilename, 128 );

    unsigned int uiLength = strlen ( szFilename );
    if ( uiLength > 0 && uiLength <= 120 )
    {
        uiLength = strlen ( szFilename );
        if ( uiLength <= 4 || stricmp ( szFilename + uiLength - 4, ".map" ) != 0 )
        {
            strcat ( szFilename, ".map" );
        }

        if ( !g_pEditor->GetMapFiles ()->Exists ( szFilename ) )
        {
            g_pEditor->GetMapFiles ()->SetFilename ( szFilename );
            g_pEditor->m_pMenu->ResetHistory ();
            g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pEditorPage );
        }
        else
        {
            strcpy ( g_pEditor->m_szFilename, szFilename );

            char szTitle [ 256 ];
            sprintf ( szTitle, "%s already exists and will be overwritten. Are you sure?", szFilename );
            g_pEditor->m_pOverwriteNewPage->SetTitle ( szTitle );
            g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pOverwriteNewPage );
            g_pEditor->m_pOverwriteNewPage->SelectIndex ( 1 );
        }
    }
    else
    {
        g_pEditor->m_pMessageBox->Show ( "Invalid filename!", 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }
}


void CEditor::Callback_OverwriteNew ( CMenuItem* pItem )
{
    g_pEditor->GetMapFiles ()->SetFilename ( g_pEditor->m_szFilename );
    g_pEditor->m_pMenu->ResetHistory ();
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pEditorPage );
}


void CEditor::Callback_AddElement ( CMenuItem* pItem )
{
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pAddElementPage );
}


void CEditor::Callback_ElementList ( CMenuItem* pItem )
{
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pObjectsPage );
}


void CEditor::Callback_CheckpointOrder ( CMenuItem* pItem )
{
    g_pEditor->m_pCheckpointOrder->Show ();
}


void CEditor::Callback_SelectTest ( CMenuPage* pPage, CMenuItem* pItem )
{
    if ( g_pEditor->m_pRaceEditor->GetTester ()->CanRestart () )
    {
        g_pEditor->m_pTestAgainItem->SetText ( "Test again [F5]" );
        g_pEditor->m_pTestFromStartItem->SetText ( "Test from start" );
    }
}


void CEditor::Callback_TestRace ( CMenuItem* pItem )
{
    if ( g_pEditor->m_pRaceEditor->GetTester ()->CanRestart () )
    {
        g_pEditor->m_pTestAgainItem->SetText ( "Test again [F5]" );
        g_pEditor->m_pTestFromStartItem->SetText ( "Test from start" );
    }

    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pTestRacePage );
}


void CEditor::Callback_RaceSettings ( CMenuItem* pItem )
{
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pRaceSettingsPage );
}


void CEditor::Callback_StartingVehicle ( CMenuItem* pItem )
{
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pStartingVehiclePage );
}


void CEditor::Callback_SetVehicle ( unsigned short usVehicleID )
{
    char* szName = g_pGame->GetModelInfo ( usVehicleID )->GetNameIfVehicle ();

    char szMessage [ 255 ] = "";
    sprintf ( szMessage, "Race starting vehicle set to %s", szName );
    g_pEditor->m_pMessageBox->Show ( szMessage, 5000, 0xAA80FFFF, 0xFF000000, 0.035f );

    if ( CClientVehicleManager::IsValidModel ( usVehicleID ) )
    {
        g_pEditor->m_pRaceEditor->GetData ()->SetVehicle ( usVehicleID );
    }
}


void CEditor::Callback_Description ( CMenuPage* pPage )
{
    char szText [ 128 ];
    pPage->GetInput ( szText, sizeof ( szText ) );
    g_pEditor->m_pRaceEditor->GetData ()->GetMetaInfo ()->SetDescription ( szText );

    if ( strlen ( szText ) > 0 )
    {
        char szMessage [ 255 ] = "";
        sprintf ( szMessage, "Race description set!", szText );
        g_pEditor->m_pMessageBox->Show ( szMessage, 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }
    else
    {
        g_pEditor->m_pMessageBox->Show ( "Race description cleared!", 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }

    g_pEditor->m_pMenu->Back ();
    g_pEditor->m_pRaceEditor->SetModified ( true );
}


void CEditor::Callback_Author ( CMenuPage* pPage )
{
    char szText [ 128 ];
    pPage->GetInput ( szText, sizeof ( szText ) );
    g_pEditor->m_pRaceEditor->GetData ()->GetMetaInfo ()->SetAuthor ( szText );

    if ( strlen ( szText ) > 0 )
    {
        char szMessage [ 255 ] = "";
        sprintf ( szMessage, "Race author set to '%s'", szText );
        g_pEditor->m_pMessageBox->Show ( szMessage, 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }
    else
    {
        g_pEditor->m_pMessageBox->Show ( "Race author cleared!", 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }

    g_pEditor->m_pMenu->Back ();
    g_pEditor->m_pRaceEditor->SetModified ( true );
}


void CEditor::Callback_ChooseVehicleID ( CMenuItem* pItem )
{
    g_pEditor->m_pVehicleIDPage->SetInput ( "" );
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pVehicleIDPage );
}


void CEditor::Callback_VehicleID ( CMenuPage* pPage )
{
    char szInput [ 64 ];
    pPage->GetInput ( szInput, sizeof ( szInput ) );

    unsigned long ulVehicleID = atoi ( szInput );
    if ( CClientVehicleManager::IsValidModel ( ulVehicleID ) )
    {
        g_pEditor->m_pRaceEditor->GetData ()->SetVehicle ( ulVehicleID );
        g_pEditor->m_pMenu->Back ();
    }
    else
    {
        g_pEditor->m_pMessageBox->Show ( "The vehicle ID you have entered is invalid! (400-611 excluding trains and trailers)", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
    }

    pPage->SetInput ( "" );
}


void CEditor::Callback_RespawnMode ( CMenuPage* pPage )
{
    char szInput [ 32 ];
    pPage->GetInput ( szInput, sizeof ( szInput ) );

    if ( stricmp ( szInput, "none" ) == 0 )
    {
        g_pEditor->GetRaceEditor ()->GetData ()->SetRespawn ( RESPAWN_NONE );
        g_pEditor->GetMenu ()->Back ();
    }
    else if ( stricmp ( szInput, "timelimit" ) == 0 )
    {
        g_pEditor->GetRaceEditor ()->GetData ()->SetRespawn ( RESPAWN_TIMELIMIT );
        g_pEditor->GetMenu ()->Back ();
    }
    else if ( stricmp ( szInput, "waves" ) == 0 )
    {
        g_pEditor->GetRaceEditor ()->GetData ()->SetRespawn ( RESPAWN_WAVES );
        g_pEditor->GetMenu ()->Back ();
    }
    else
    {
        g_pEditor->m_pMessageBox->Show ( "The respawn mode you entered is invalid", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
        pPage->SetInput ( "" );
        return;
    }

    g_pEditor->GetRaceEditor ()->SetModified ( true );
}


void CEditor::Callback_RespawnTime ( CMenuPage* pPage )
{
    char szInput [ 32 ];
    pPage->GetInput ( szInput, sizeof ( szInput ) );

    unsigned long ulSeconds = atol ( szInput );
    if ( ulSeconds > 255 )
    {
        g_pEditor->m_pMessageBox->Show ( "Max respawn time is 255", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
    }
    else
    {
        g_pEditor->m_pRaceEditor->GetData ()->SetRespawnTime ( ulSeconds * 1000 );
        pPage->SetInput ( "" );
        g_pEditor->m_pRaceEditor->SetModified ( true );
        g_pEditor->m_pMenu->Back ();
    }
}


void CEditor::Callback_Duration ( CMenuPage* pPage )
{
    char szInput [ 32 ];
    pPage->GetInput ( szInput, sizeof ( szInput ) );

    unsigned long ulSeconds = atol ( szInput );
    if ( ulSeconds != 0 && ulSeconds < 10 )
    {
        g_pEditor->m_pMessageBox->Show ( "Minimum value for max duration is 10 seconds or 0 = infinite", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
    }
    else
    {
        g_pEditor->m_pRaceEditor->GetData ()->SetDuration ( ulSeconds * 1000 );
        pPage->SetInput ( "" );
        g_pEditor->m_pRaceEditor->SetModified ( true );
        g_pEditor->m_pMenu->Back ();
    }
}


void CEditor::Callback_ShowWeather ( CMenuItem* pItem )
{
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pWeatherPage );
}


void CEditor::Callback_ShowTime ( CMenuItem* pItem )
{
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pTimePage );
}


void CEditor::Callback_ShowMeta ( CMenuItem* pItem )
{
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pMetaPage );
}


void CEditor::Callback_SelectWeather ( CMenuPage* pPage, CMenuItem* pItem )
{
    g_pMultiplayer->DisableClouds ( false );
    g_pEditor->m_pRaceEditor->GetTester ()->SetWeather ( reinterpret_cast < unsigned long > ( pItem->GetData () ) );
}


void CEditor::Callback_EscapeWeather ( CMenuPage* pPage )
{
    g_pMultiplayer->DisableClouds ( true );
    g_pEditor->m_pRaceEditor->GetTester ()->SetWeather ( 0 );
}


void CEditor::Callback_Weather ( CMenuItem* pItem )
{
    char szWeather [ 50 ] = "";
    switch ( reinterpret_cast < unsigned long > ( pItem->GetData () ) )
    {
        case 0:
            strcpy ( szWeather, "Sunny" );
            break;
        case 1:
            strcpy ( szWeather, "Slightly cloudy" );
            break;
        case 2:
            strcpy ( szWeather, "Cloudy" );
            break;
        case 3:
            strcpy ( szWeather, "Very cloudy" );
            break;
        case 4:
            strcpy ( szWeather, "Grey clouds" );
            break;
        case 5:
            strcpy ( szWeather, "Big clouds" );
            break;
        case 6:
            strcpy ( szWeather, "Yellow sky" );
            break;
        case 7:
            strcpy ( szWeather, "Grey fog" );
            break;
        case 8:
            strcpy ( szWeather, "Thunderstorm" );
            break;
        case 9:
            strcpy ( szWeather, "Fog" );
            break;
    }

    char szMessage [ 255 ] = "";
    sprintf ( szMessage, "Race weather set to %s", szWeather );
    g_pEditor->m_pMessageBox->Show ( szMessage, 5000, 0xAA80FFFF, 0xFF000000, 0.035f );

    g_pEditor->m_pRaceEditor->GetData ()->SetWeather ( reinterpret_cast < unsigned long > ( pItem->GetData () ) );
    g_pEditor->m_pMenu->Back ();
    g_pMultiplayer->DisableClouds ( true );
    g_pEditor->m_pRaceEditor->GetTester ()->SetWeather ( 0 );
}


void CEditor::Callback_Time ( CMenuPage* pPage )
{
    char szInput [ 128 ];
    pPage->GetInput ( szInput, sizeof ( szInput ) );

    char* szHour = strtok ( szInput, " " );
    char* szMinute = strtok ( NULL, " " );
    if ( szHour && szMinute )
    {
        unsigned long ulHour = atol ( szHour );
        unsigned long ulMinute = atol ( szMinute );
        if ( ulHour < 24 && ulMinute < 60 )
        {
            g_pEditor->m_pRaceEditor->GetData ()->SetTime ( ulHour, ulMinute );
            g_pEditor->m_pMenu->Back ();

            sprintf ( szInput, "Time set to %02u:%02u!", ulHour, ulMinute );
            g_pEditor->m_pMessageBox->Show ( szInput, 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
        }
        else
        {
            g_pEditor->m_pMessageBox->Show ( "The time you entered is invalid! Format is HH MM.", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
        }
    }
    else
    {
        g_pEditor->m_pMessageBox->Show ( "The time you entered is invalid! Format is HH MM.", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
    }
}


void CEditor::Callback_TestAgain ( CMenuItem* pItem )
{
    g_pEditor->m_pRaceEditor->GetTester ()->Restart ();
}


void CEditor::Callback_TestFromStart ( CMenuItem* pItem )
{
    g_pEditor->m_pRaceEditor->GetTester ()->Start ( 0 );
}


void CEditor::Callback_TestVehicle ( unsigned short usVehicleID )
{
    g_pEditor->m_pMenu->Back ();
    g_pEditor->m_pRaceEditor->GetTester ()->Start ( usVehicleID );
}


void CEditor::Callback_TestFromPosition ( CMenuItem* pItem )
{
    CVector* pvecTarget = g_pEditor->m_pRaceEditor->GetCamera ()->GetTarget ();
    if ( pvecTarget->fX == 0 && pvecTarget->fY == 0 && pvecTarget->fZ == 0 )
    {
        g_pEditor->m_pMessageBox->Show ( "Aim the cursor at a point on the ground where you wish to start the race from", 50000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }
    else
    {
        g_pEditor->m_pRaceEditor->GetTester ()->Start ( *pvecTarget, static_cast < int > ( g_pEditor->m_pManager->GetCamera ()->GetCameraRotation () + 180.0f ), 0, true );
    }
}


void CEditor::Callback_TestPositionVehicle ( unsigned short usVehicleID )
{
    g_pEditor->m_pMenu->Back ();

    CVector vecPosition = *g_pEditor->m_pRaceEditor->GetCamera ()->GetTarget ();
    vecPosition.fZ += 1.5f;
    g_pEditor->m_pRaceEditor->GetTester ()->Start ( vecPosition, g_pEditor->m_iTestRotation, usVehicleID, true );
}


void CEditor::Callback_VehicleGroup ( CMenuItem* pItem )
{
    char szFilename [ 260 ] = "";
    char szGroup [ 260 ] = "";
    pItem->GetText ( szGroup, 260 );
    sprintf ( szFilename, "%s\\vehicles\\%s.vehicles", g_pEditor->m_szModPath, szGroup );

    g_pEditor->m_pObjectBrowser->SetVehicleCallback ( reinterpret_cast < ObjectBrowserCallback > ( pItem->GetData () ) );
    g_pEditor->m_pObjectBrowser->Show ( g_pEditor->m_pBrowserMenu, szFilename, BROWSER_VEHICLES, szGroup );
}


void CEditor::Callback_Save ( CMenuItem* pItem )
{
    g_pEditor->GetMapFiles ()->SaveCurrent ();
}


void CEditor::Callback_SaveAsInput ( CMenuPage* pPage )
{
    char szFilename [ 128 ] = "";
    pPage->GetInput ( szFilename, 128 );

    unsigned int uiLength = strlen ( szFilename );
    if ( uiLength > 0 && uiLength <= 120 )
    {
        uiLength = strlen ( szFilename );
        if ( uiLength <= 4 || stricmp ( szFilename + uiLength - 4, ".map" ) != 0 )
        {
            strcat ( szFilename, ".map" );
        }

        if ( !g_pEditor->GetMapFiles ()->Exists ( szFilename ) )
        {
            g_pEditor->GetMapFiles ()->Save ( szFilename );
            g_pEditor->m_pMenu->Back ();
        }
        else
        {
            strcpy ( g_pEditor->m_szFilename, szFilename );

            char szTitle [ 256 ];
            sprintf ( szTitle, "%s already exists and will be overwritten. Are you sure?", szFilename );
            g_pEditor->m_pOverwriteSavePage->SetTitle ( szTitle );
            g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pOverwriteSavePage );
            g_pEditor->m_pOverwriteSavePage->SelectIndex ( 1 );
        }
    }
    else
    {
        g_pEditor->m_pMessageBox->Show ( "Invalid filename!", 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }
}


void CEditor::Callback_OverwriteSave ( CMenuItem* pItem )
{
    g_pEditor->GetMapFiles ()->Save ( g_pEditor->m_szFilename );
    g_pEditor->m_pMenu->ResetHistory ();
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pEditorPage );
}


void CEditor::Callback_Back ( CMenuItem* pItem )
{
    g_pEditor->m_pMenu->Back ();
}


void CEditor::Callback_CreateSpawnpoint ( CMenuItem* pItem )
{
    if ( g_pEditor->m_pRaceEditor->GetData ()->CountSpawnpoints () < 32 )
    {
        CEditorSpawnpoint* pSpawnpoint = g_pEditor->m_pRaceEditor->GetData ()->CreateSpawnpoint ();
        if ( pSpawnpoint )
        {
            g_pEditor->m_pRaceEditor->PlaceNew ( pSpawnpoint );
        }
    }
    else
    {
        g_pEditor->m_pMessageBox->Show ( "Too many spawnpoints! (max 32)", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
    }
}


void CEditor::Callback_CreateCheckpoint ( CMenuItem* pItem )
{
    if ( g_pEditor->m_pRaceEditor->GetData ()->CountCheckpoints () < 255 )
    {
        CEditorCheckpoint* pLast = g_pEditor->m_pRaceEditor->GetData ()->GetLastCheckpoint ();
        if ( pLast && pLast->GetCheckpointType () == CClientCheckpoint::TYPE_NONE )
        {
            pLast->SetCheckpointType ( CClientCheckpoint::TYPE_NORMAL );
        }

        CEditorCheckpoint* pCheckpoint = g_pEditor->m_pRaceEditor->GetData ()->CreateCheckpoint ();
        if ( pCheckpoint )
        {
            pCheckpoint->SetCheckpointType ( CClientCheckpoint::TYPE_NONE );
            g_pEditor->m_pRaceEditor->PlaceNew ( pCheckpoint );
        }
    }
    else
    {
        g_pEditor->m_pMessageBox->Show ( "Too many checkpoints! (max 255)", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
    }
}


void CEditor::Callback_CreatePickup ( CMenuItem* pItem )
{
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pAddPickupPage );
}


void CEditor::Callback_CreateObject ( CMenuItem* pItem )
{
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pModelPage );
}


void CEditor::Callback_ListAll ( CMenuItem* pItem )
{
    g_pEditor->m_pElementList->Show ( 0 );
}


void CEditor::Callback_CreateVehicleChangePickup ( CMenuItem* pItem )
{
    CVector vecPosition;
    CPickup* pPickup = g_pEditor->m_pRaceEditor->GetPickupManager ()->AddVehicleChange ( 0xFFFFFFFF, vecPosition );
    static_cast < CVehicleChangePickup* > ( pPickup )->SetVehicle ( 445 );
    if ( pPickup )
    {
        CEditorPickup* pNew = g_pEditor->m_pRaceEditor->GetData ()->CreatePickup ( pPickup );
        if ( pNew )
        {
            g_pEditor->m_pRaceEditor->PlaceNew ( pNew );
        }
    }
}


void CEditor::Callback_CreateNitroPickup ( CMenuItem* pItem )
{
    CVector vecPosition;
    CPickup* pPickup = g_pEditor->m_pRaceEditor->GetPickupManager ()->AddNitro ( 0xFFFFFFFF, vecPosition );
    if ( pPickup )
    {
        CEditorPickup* pNew = g_pEditor->m_pRaceEditor->GetData ()->CreatePickup ( pPickup );
        if ( pNew )
        {
            g_pEditor->m_pRaceEditor->PlaceNew ( pNew );
        }
    }
}


void CEditor::Callback_CreateRepairPickup ( CMenuItem* pItem )
{
    CVector vecPosition;
    CPickup* pPickup = g_pEditor->m_pRaceEditor->GetPickupManager ()->AddRepair ( 0xFFFFFFFF, vecPosition );
    if ( pPickup )
    {
        CEditorPickup* pNew = g_pEditor->m_pRaceEditor->GetData ()->CreatePickup ( pPickup );
        if ( pNew )
        {
            g_pEditor->m_pRaceEditor->PlaceNew ( pNew );
        }
    }
}


void CEditor::Callback_ListCheckpoints ( CMenuItem* pItem )
{
    g_pEditor->m_pElementList->Show ( 1 );
}


void CEditor::Callback_ListObjects ( CMenuItem* pItem )
{
    g_pEditor->m_pElementList->Show ( 2 );
}


void CEditor::Callback_ListPickups ( CMenuItem* pItem )
{
    g_pEditor->m_pElementList->Show ( 3 );
}


void CEditor::Callback_ListSpawnpoints ( CMenuItem* pItem )
{
    g_pEditor->m_pElementList->Show ( 4 );
}


void CEditor::Callback_ModelID ( CMenuPage* pPage )
{
    char szInput [ 20 ] = "";
    pPage->GetInput ( szInput, sizeof ( szInput ) );

    unsigned long ulModelID = atol ( szInput );
    if ( !CClientObjectManager::IsValidModel ( ulModelID ) )
    {
        g_pEditor->m_pMessageBox->Show ( "The model ID you have entered is invalid!", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
    }
    else
    {
        CEditorObject* pObject = g_pEditor->m_pRaceEditor->GetData ()->CreateObject ( ulModelID );
        if ( pObject )
        {
            g_pEditor->m_pRaceEditor->PlaceNew ( pObject );
            g_pEditor->m_pMessageBox->Show ( "Model created! Move the model with the camera, press the left mouse button to place and edit it.", 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
        }
        g_pEditor->m_pMenu->Back ();
    }
}


void CEditor::Callback_ModelDirectory ( CMenuItem* pItem )
{
    char szPath [ 260 ] = "";
    if ( !pItem->GetString () )
    {
        _snprintf ( szPath, 260, "%s\\objects", g_pEditor->m_szModPath );
    }
    else
    {
        sprintf ( szPath, "%s", pItem->GetString () );
        g_pEditor->m_pMenu->Back ();
    }
    g_pEditor->ShowModelGroups ( szPath );
}


void CEditor::Callback_ModelGroup ( CMenuItem* pItem )
{
    char szFilename [ 260 ] = "";
    char szGroup [ 260 ] = "";
    pItem->GetText ( szGroup, 260 );
    sprintf ( szFilename, "%s\\objects\\%s.models", szGroup, g_pEditor->m_szModPath );

    g_pEditor->m_pObjectBrowser->Show ( g_pEditor->m_pMenu, pItem->GetString (), BROWSER_OBJECTS, szGroup );
}


void CEditor::Callback_UnloadNoSave ( CMenuItem* pItem )
{
    g_pEditor->GetMapFiles ()->New ();
    g_pEditor->m_pMenu->ResetHistory ();
    g_pEditor->m_pMenu->SetPage ( g_pEditor->m_pMainPage );
}


void CEditor::SetDebug ( bool bDebug )
{
    m_bDebug = bDebug;
}


bool CEditor::IsDebug ( void )
{
    return m_bDebug;
}


bool CEditor::MessageHandler ( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam )
{
    hGameWindow = hWnd;

    if ( g_pEditor )
    {
        if ( !g_pEditor->m_pRaceEditor->GetElementEdit ()->IsSelected () || uMsg != WM_KEYDOWN || wParam != VK_ESCAPE )
        {
            g_pEditor->m_pMenuManager->ProcessMessage ( uMsg, wParam, lParam );
        }

        if ( g_pEditor->m_pRaceEditor->ProcessMessage ( uMsg, wParam, lParam ) || g_pEditor->m_pCheckpointOrder->ProcessMessage ( uMsg, wParam, lParam ) )
        {
            return true;
        }

        if ( uMsg == WM_KEYDOWN && wParam == VK_F5 )
        {
            if ( !g_pEditor->m_pRaceEditor->GetTester ()->IsTesting () )
            {
                if ( !g_pEditor->m_pObjectBrowser->IsActive () )
                {
                    if ( g_pEditor->m_pRaceEditor->GetTester ()->CanRestart () && !( GetAsyncKeyState ( VK_SHIFT ) & 0x80000000 ) )
                    {
                        Callback_TestAgain ( NULL );
                    }
                    else
                    {
                        Callback_TestFromStart ( NULL );
                    }
                    return true;
                }
            }
            else
            {
                g_pEditor->m_pMessageBox->Show ( "Already testing! Press escape to leave test mode.", 4000, 0xAA80FFFF, 0xFF000000, 0.035f );
            }
        }

        return false;
    }

    return false;
}


void CEditor::DoPulse ( void )
{
    g_pKeyBinds->DoPulse ();

    if ( m_bStarted )
    {
        if ( m_pManager )
            m_pManager->DoPulse ();
        if ( m_pRaceEditor )
            m_pRaceEditor->DoPulse ();
        if ( m_pObjectBrowser )
            m_pObjectBrowser->DoPulse ();
        if ( m_pElementList )
            m_pElementList->DoPulse ();
        if ( m_pMessageBox )
            m_pMessageBox->Draw ();
        if ( m_pCheckpointOrder )
            m_pCheckpointOrder->DoPulse ();

        g_pCore->GetGraphics ()->GetViewportWidth ();
        g_pCore->GetGraphics ()->GetViewportHeight ();

        g_pGame->GetPathFind ()->SetPedDensity ( 0 );
        g_pGame->GetPathFind ()->SetVehicleDensity ( 0 );

        m_pMenuManager->Draw ();
        m_pPickupManager->Draw ();

        // Fade the camera in after a few frames
        static int iFrames = 0;
        if ( iFrames < 100 )
        {
            iFrames++;
            if ( iFrames == 5 )
            {
                g_pGame->GetCamera ()->Fade ( 1.0f, 1 );
            }
        }

        if ( m_bDebug )
        {
            float fWidth = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportWidth () );
            float fHeight = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportHeight () );

            CPools* pPools = g_pGame->GetPools ();
            int iEntryInfoNodes = pPools->GetEntryInfoNodePool ()->GetNumberOfUsedSpaces ();
            int iSingleLinks = pPools->GetPtrNodeSingleLinkPool ()->GetNumberOfUsedSpaces ();
            int iDoubleLinks = pPools->GetPtrNodeDoubleLinkPool ()->GetNumberOfUsedSpaces ();

            char szText [ 255 ] = "";
            unsigned long ulColor;
            if ( iEntryInfoNodes < 2300 && iSingleLinks < 70000 && iDoubleLinks < 3200 )
            {
                // The limit for the double links is the one for the single links
                if ( iEntryInfoNodes > 2300 * 0.9 || iSingleLinks > 70000 * 0.9 || iDoubleLinks > 70000 * 0.9 )
                {
                    ulColor = 0xFFFF8040;
                }
                else
                {
                    ulColor = 0xFFFFFFFF;
                }
            }
            else
            {
                ulColor = 0xFFFF0000;
            }

            sprintf ( szText, "Entry Info Nodes: %d/%d\nPointer node single links: %d/%d\nPointer node double links: %d/%d", iEntryInfoNodes, 2300, iSingleLinks, 70000, iDoubleLinks, 3200 );
            g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( fWidth * 0.8 ), static_cast < int > ( fHeight * 0.25 ), static_cast < int > ( fWidth * 0.98 ), static_cast < int > ( fHeight * 0.7 ), ulColor, szText, 1.0f, 2 );
        }
    }
    else
    {
        if ( g_pGame->GetSystemState () == 9 )
        {
            Start ();
        }
    }

    m_pScreenshot->DoPulse ();

    if ( g_pGame )
    {
        static bool bFocused = g_pGame->HasFocus ();

        if ( bFocused && GetForegroundWindow () != hGameWindow )
        {
            g_pMultiplayer->AllowMouseMovement ( true );
            g_pMultiplayer->DoSoundHacksOnLostFocus ( true );
        }
        else if ( !bFocused && GetForegroundWindow () == hGameWindow )
        {
            g_pMultiplayer->AllowMouseMovement ( false );
            g_pMultiplayer->DoSoundHacksOnLostFocus ( false );
        }
        bFocused = GetForegroundWindow () == hGameWindow;
    }
}


void CEditor::ShowVehicleGroups ( CMenu* pMenu, ObjectBrowserCallback pfnCallback )
{
    g_pEditor->m_pVehicleGroupPage->DeleteAll ();

    char szName [ 260 ] = "";
    char szFilename [ 260 ] = "";
    char szSearch [ 260 ] = "";
    char szFormat [ 260 ] = "";
    _snprintf ( szSearch, 260, "%s\\vehicles\\*.vehicles", g_pEditor->m_szModPath );
    _snprintf ( szFormat, 260, "%s\\vehicles\\%s", g_pEditor->m_szModPath, "%s" );

    WIN32_FIND_DATA FindData;
    HANDLE hFind = FindFirstFile ( szSearch, &FindData );
    if ( hFind != INVALID_HANDLE_VALUE )
    {
        do
        {
            sprintf ( szFilename, szFormat, FindData.cFileName );

            FILE* pFile = fopen ( szFilename, "rb" );
            fseek ( pFile, 0, SEEK_END );
            long lSize = ftell ( pFile );
            fclose ( pFile );

            if ( lSize != 0 )
            {
                CMenuItem* pItem = g_pEditor->m_pVehicleGroupPage->AddItem ( Callback_VehicleGroup );

                for ( int i = strlen ( FindData.cFileName ); i >= 0; i-- )
                {
                    if ( FindData.cFileName [ i ] == '.' )
                    {
                        memcpy ( szName, FindData.cFileName, i );
                        szName [ i ] = 0;
                        break;
                    }
                }

                pItem->SetText ( szName );
                pItem->SetData ( reinterpret_cast < void* > ( pfnCallback ) );
            }
        }
        while ( FindNextFile ( hFind, &FindData ) );

        FindClose ( hFind );
    }

    m_pBrowserMenu = pMenu;
    g_pEditor->m_pVehicleGroupPage->SetMenu ( pMenu );
    pMenu->SetPage ( g_pEditor->m_pVehicleGroupPage );
}
