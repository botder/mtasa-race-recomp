#ifndef __CElementEdit_H
#define __CElementEdit_H

typedef void (*ElementEditCallback) ( bool bPlaced );

class CElementEdit
{
public:
    CElementEdit ( CClientManager* pManager, CMenuManager* pMenuManager, CMenu* pMenu );
    ~CElementEdit ( void );

    void DoPulse ( void );
    bool ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam );
    void Deselect ( bool bPlaced );
    void SetCallback ( ElementEditCallback pfnCallback );
    void Select ( CEditorElement* pElement );
    CMenu* GetMenu ( void );
    bool IsSelected ( void );

private:
    void SwitchCheckpointType ( void );
    void Clone ( void );
    void DrawStatus ( void );
    void DrawTasks ( void );
    void DrawLocation ( void );
    void DrawDefaultTask ( void );
    void DrawWanderTask ( CTaskComplexWander* pTask );

    static void Callback_Name ( CMenuPage* pPage );
    static void Callback_Position ( CMenuPage* pPage );
    static void Callback_Rotation ( CMenuPage* pPage );
    static void Callback_CheckpointVehicle ( unsigned short usVehicleID );
    static void Callback_ClearCheckpointVehicle ( CMenuItem* pItem );
    static void Callback_CheckpointSize ( CMenuPage* pPage );
    static void Callback_CheckpointColor ( CMenuPage* pPage );
    static void Callback_RespawnTime ( CMenuPage* pPage );
    static void Callback_PickupVehicle ( unsigned short usVehicleID );
    static void Callback_ChangeName ( CMenuItem* pItem );
    static void Callback_ChangePosition ( CMenuItem* pItem );
    static void Callback_ChangeRotation ( CMenuItem* pItem );
    static void Callback_SetCheckpointVehicle ( CMenuItem* pItem );
    static void Callback_SetSize ( CMenuItem* pItem );
    static void Callback_SetColor ( CMenuItem* pItem );
    static void Callback_SetRespawnTime ( CMenuItem* pItem );
    static void Callback_SetPickupVehicle ( CMenuItem* pItem );

    CClientManager* m_pManager;
    CMenuPage* m_pCheckpointPage;
    CMenuPage* m_pObjectPage;
    CMenuPage* m_pPickupPage;
    CMenuPage* m_pSpawnpointPage;
    CMenuPage* m_pVehicleChangePage;
    CMenuPage* m_pInputPage;
    CMenuManager* m_pMenuManager;
    CMenu* m_pMainMenu;
    CMenu* m_pMenu;
    CEditorElement* m_pElement;
    CClientEntity* m_pEntity;
    C3DMarker* m_p3DMarker;
    CClientRadarMarker* m_pRadarMarker;
    ElementEditCallback m_pfnCallback;
    int m_iTab;
    bool m_bRight;
    bool m_bLeft;
    bool m_bForward;
    bool m_bBackward;
    bool m_bUp;
    bool m_bDown;
    bool m_bControl;
    bool m_bShift;
    bool m_bSlow;
    bool m_bSnap;
    bool m_bViewDown;
    bool m_bDeleteReleased;
    bool m_bCloneReleased;
    bool m_bTypeReleased;
    short m_sWheel;
    bool m_bRedUp;
    bool m_bRedDown;
    bool m_bGreenUp;
    bool m_bGreenDown;
    bool m_bBlueUp;
    bool m_bBlueDown;
    bool m_bEditingColor;
    bool m_bSizeUp;
    bool m_bSizeDown;
    bool m_bMenuVisible;
    bool m_bMenuAllowed;
    float m_fWidth;
    float m_fHeight;
    int m_iFontHeight;
    float m_fTabTop;
    float m_fTabHeight;
    float m_fTabLeft;
    float m_fTabRight;
    float m_fTabY1;
    float m_fTabY2;
    float m_fTabWidth;
};

#endif
