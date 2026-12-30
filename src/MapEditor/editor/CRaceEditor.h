#ifndef __CRaceEditor_H
#define __CRaceEditor_H

class CEditor;
class CEditorCamera;
class CElementEdit;
class CMenu;
class CMenuManager;
class CRaceTester;

class CRaceEditor
{
public:
    CRaceEditor ( CEditor* pEditor, CClientManager* pManager, CMenuManager* pMenuManager, CMenu* pMenu );
    ~CRaceEditor ( void );

    void Disable ( void );
    void Enable ( void );
    void Render ( void );
    void DoPulse ( void );
    void PlaceNew ( CEditorElement* pElement );
    void CancelPlacing ( void );
    bool ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam );
    void SetPlacing ( bool bPlacing ) { m_bPlacing = bPlacing; }

    CEditorData* GetData ( void ) { return m_pData; }
    CEditorCamera* GetCamera ( void ) { return m_pCamera; }
    CElementEdit* GetElementEdit ( void ) { return m_pElementEdit; }
    CPickupManager* GetPickupManager ( void ) { return m_pPickupManager; }
    CRaceTester* GetTester ( void ) { return m_pTester; }

    bool IsModified ( void ) { return m_bModified; }
    void SetModified ( bool bModified ) { m_bModified = bModified; }

private:
    CEditor* m_pEditor;
    CClientManager* m_pManager;
    CMenuManager* m_pMenuManager;
    CClientCheckpointManager* m_pCheckpointManager;
    CClientPlayerManager* m_pPlayerManager;
    CClientTextDisplayManager* m_pTextDisplayManager;
    CEditorData* m_pData;
    CEditorCamera* m_pCamera;
    CElementEdit* m_pElementEdit;
    CPickupManager* m_pPickupManager;
    CRaceTester* m_pTester;
    bool m_bEnabled;
    bool m_bPlacing;
    short m_sWheel;
    CVector m_vecOffset;
    bool m_bModified;
};

#endif
