#ifndef __CEditor_H
#define __CEditor_H

class CExceptionInformation;

class CEditor
{
public:
    CEditor ( void );
    ~CEditor ( void );

    void Render ( void );
    void PreFrame ( void );
    void HandleException ( CExceptionInformation* pExceptionInformation );
    void Start ( void );
    void DoPulse ( void );

    void SetDebug ( bool bDebug );
    bool IsDebug ( void );

    void ShowVehicleGroups ( CMenu* pMenu, ObjectBrowserCallback pfnCallback );
    void ShowModelGroups ( const char* szPath );

    CClientManager* GetManager ( void ) { return m_pManager; }
    CMenu* GetMenu ( void ) { return m_pMenu; }
    CCheckpointOrder* GetCheckpointOrder ( void ) { return m_pCheckpointOrder; }
    CObjectBrowser* GetObjectBrowser ( void ) { return m_pObjectBrowser; }
    CElementList* GetElementList ( void ) { return m_pElementList; }
    CRaceEditor* GetRaceEditor ( void ) { return m_pRaceEditor; }
    CMapFiles* GetMapFiles ( void ) { return m_pMapFiles; }
    const char* GetModPath ( void ) { return m_szModPath; }
    CMenuPage* GetEditorPage ( void ) { return m_pEditorPage; }
    CMenuPage* GetTestRacePage ( void ) { return m_pTestRacePage; }
    CMessageBox* GetMessageBox ( void ) { return m_pMessageBox; }

private:
    void CreateMenus ( void );
    void DestroyMenus ( void );

    static bool KeyBindsHandler ( void );
    static bool MessageHandler ( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam );

    static void Callback_LoadRace ( CMenuItem* pItem );
    static void Callback_Exit ( CMenuItem* pItem );
    static void Callback_EscapeMain ( CMenuPage* pPage );
    static void Callback_NewRaceInput ( CMenuPage* pPage );
    static void Callback_OverwriteNew ( CMenuItem* pItem );
    static void Callback_AddElement ( CMenuItem* pItem );
    static void Callback_ElementList ( CMenuItem* pItem );
    static void Callback_CheckpointOrder ( CMenuItem* pItem );
    static void Callback_SelectTest ( CMenuPage* pPage, CMenuItem* pItem );
    static void Callback_TestRace ( CMenuItem* pItem );
    static void Callback_RaceSettings ( CMenuItem* pItem );
    static void Callback_StartingVehicle ( CMenuItem* pItem );
    static void Callback_SetVehicle ( unsigned short usVehicleID );
    static void Callback_Description ( CMenuPage* pPage );
    static void Callback_Author ( CMenuPage* pPage );
    static void Callback_ChooseVehicleID ( CMenuItem* pItem );
    static void Callback_VehicleID ( CMenuPage* pPage );
    static void Callback_RespawnMode ( CMenuPage* pPage );
    static void Callback_RespawnTime ( CMenuPage* pPage );
    static void Callback_Duration ( CMenuPage* pPage );
    static void Callback_ShowWeather ( CMenuItem* pItem );
    static void Callback_ShowTime ( CMenuItem* pItem );
    static void Callback_ShowMeta ( CMenuItem* pItem );
    static void Callback_SelectWeather ( CMenuPage* pPage, CMenuItem* pItem );
    static void Callback_EscapeWeather ( CMenuPage* pPage );
    static void Callback_Weather ( CMenuItem* pItem );
    static void Callback_Time ( CMenuPage* pPage );
    static void Callback_TestAgain ( CMenuItem* pItem );
    static void Callback_TestFromStart ( CMenuItem* pItem );
    static void Callback_TestVehicle ( unsigned short usVehicleID );
    static void Callback_TestFromPosition ( CMenuItem* pItem );
    static void Callback_TestPositionVehicle ( unsigned short usVehicleID );
    static void Callback_VehicleGroup ( CMenuItem* pItem );
    static void Callback_Save ( CMenuItem* pItem );
    static void Callback_SaveAsInput ( CMenuPage* pPage );
    static void Callback_OverwriteSave ( CMenuItem* pItem );
    static void Callback_Back ( CMenuItem* pItem );
    static void Callback_CreateSpawnpoint ( CMenuItem* pItem );
    static void Callback_CreateCheckpoint ( CMenuItem* pItem );
    static void Callback_CreatePickup ( CMenuItem* pItem );
    static void Callback_CreateObject ( CMenuItem* pItem );
    static void Callback_ListAll ( CMenuItem* pItem );
    static void Callback_CreateVehicleChangePickup ( CMenuItem* pItem );
    static void Callback_CreateNitroPickup ( CMenuItem* pItem );
    static void Callback_CreateRepairPickup ( CMenuItem* pItem );
    static void Callback_ListCheckpoints ( CMenuItem* pItem );
    static void Callback_ListObjects ( CMenuItem* pItem );
    static void Callback_ListPickups ( CMenuItem* pItem );
    static void Callback_ListSpawnpoints ( CMenuItem* pItem );
    static void Callback_ModelID ( CMenuPage* pPage );
    static void Callback_ModelDirectory ( CMenuItem* pItem );
    static void Callback_ModelGroup ( CMenuItem* pItem );
    static void Callback_UnloadNoSave ( CMenuItem* pItem );
    static void Callback_NewRace ( CMenuItem* pItem );
    static void Callback_SetDescription ( CMenuItem* pItem );
    static void Callback_SetAuthor ( CMenuItem* pItem );
    static void Callback_BrowseVehicle ( CMenuItem* pItem );
    static void Callback_SetRespawnMode ( CMenuItem* pItem );
    static void Callback_SetRespawnTime ( CMenuItem* pItem );
    static void Callback_SetDuration ( CMenuItem* pItem );
    static void Callback_TestCustomVehicle ( CMenuItem* pItem );
    static void Callback_TestFromPositionVehicle ( CMenuItem* pItem );
    static void Callback_SaveAs ( CMenuItem* pItem );
    static void Callback_UnloadRace ( CMenuItem* pItem );
    static void Callback_EscapeEditor ( CMenuPage* pPage );
    static void Callback_ChooseModelID ( CMenuItem* pItem );
    static void Callback_UnloadSave ( CMenuItem* pItem );
    static void Callback_EscapeModelGroup ( CMenuPage* pPage );
    static void Callback_None ( CMenuItem* pItem );

    bool m_bStarted;
    CClientManager* m_pManager;
    CClientCheckpointManager* m_pCheckpointManager;
    CClientPlayerManager* m_pPlayerManager;
    CClientRadarMarkerManager* m_pRadarMarkerManager;
    CClientVehicleManager* m_pVehicleManager;
    CMenu* m_pMenu;
    CMenuPage* m_pMainPage;
    CMenuPage* m_pNewRacePage;
    CMenuPage* m_pEditorPage;
    CMenuPage* m_pAddElementPage;
    CMenuPage* m_pAddPickupPage;
    CMenuPage* m_pObjectsPage;
    CMenuPage* m_pEditObjectPage;
    CMenuPage* m_pSaveAsPage;
    CMenuPage* m_pSaveFirstPage;
    CMenuPage* m_pModelIDPage;
    CMenuPage* m_pModelPage;
    CMenuPage* m_pModelGroupPage;
    CMenuPage* m_pStartingVehiclePage;
    CMenuPage* m_pVehicleIDPage;
    CMenuPage* m_pVehicleGroupPage;
    int m_iUnknown58;
    int m_iUnknown5C;
    CMenuPage* m_pTestRacePage;
    CMenuPage* m_pRaceSettingsPage;
    CMenuPage* m_pWeatherPage;
    CMenuPage* m_pTimePage;
    CMenuPage* m_pMetaPage;
    CMenuPage* m_pMetaInputPage;
    CMenuPage* m_pOverwriteNewPage;
    CMenuPage* m_pOverwriteSavePage;
    char m_szFilename [ 136 ];
    CMenuItem* m_pTestAgainItem;
    CMenuItem* m_pTestFromStartItem;
    CMenuManager* m_pMenuManager;
    CCheckpointOrder* m_pCheckpointOrder;
    CPickupManager* m_pPickupManager;
    CObjectBrowser* m_pObjectBrowser;
    CElementList* m_pElementList;
    CRaceEditor* m_pRaceEditor;
    CMapFiles* m_pMapFiles;
    CMessageBox* m_pMessageBox;
    CClientScreenshot* m_pScreenshot;
    CMenu* m_pBrowserMenu;
    int m_iTestRotation;
    char m_szModPath [ MAX_PATH ];
    bool m_bDebug;
};

extern CEditor* g_pEditor;

#endif
