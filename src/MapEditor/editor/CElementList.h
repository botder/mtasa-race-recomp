#ifndef __CElementList_H
#define __CElementList_H

class CElementList
{
public:
    CElementList ( CClientManager* pManager, CEditorData* pData, CMenu* pMenu );
    ~CElementList ( void );

    void DoPulse ( void );

    void Show ( int iType );
    void Refresh ( void );

private:
    static void Callback_Select ( CMenuPage* pPage, CMenuItem* pItem );
    static void Callback_Show ( CMenuPage* pPage );
    static void Callback_Escape ( CMenuPage* pPage );
    static void Callback_Edited ( bool bPlaced );
    static void Callback_Item ( CMenuItem* pItem );

    CClientManager* m_pManager;
    CEditorData* m_pData;
    CMenu* m_pMenu;
    int m_iType;
    bool m_bActive;
    CMenuPage* m_pPage;
};

#endif
