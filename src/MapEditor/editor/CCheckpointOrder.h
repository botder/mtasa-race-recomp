#ifndef __CCheckpointOrder_H
#define __CCheckpointOrder_H

class CCheckpointOrder
{
public:
    CCheckpointOrder ( CClientManager* pManager, CMenu* pMenu, CEditorData* pData );
    ~CCheckpointOrder ( void );

    void DoPulse ( void );

    bool IsActive ( void );
    bool ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam );

    void Show ( void );
    void Refresh ( void );

private:
    static void Callback_Select ( CMenuPage* pPage, CMenuItem* pItem );
    static void Callback_Escape ( CMenuPage* pPage );
    static void Callback_Move ( CMenuPage* pPage, CMenuItem* pItem );

    CClientManager* m_pManager;
    CMenu* m_pMenu;
    CEditorData* m_pData;
    CMenuPage* m_pPage;
    bool m_bActive;
    bool m_bKeyDown;
    CEditorCheckpoint* m_pCheckpoint;
};

#endif
