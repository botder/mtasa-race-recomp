#ifndef __CMenuPage_H
#define __CMenuPage_H

class CMenuPage;

typedef void (*MenuPageCallback) ( CMenuPage* pPage );
typedef void (*MenuPageItemCallback) ( CMenuPage* pPage, CMenuItem* pItem );

enum
{
    MENUPAGE_LIST = 0,
    MENUPAGE_REORDER = 1,
    MENUPAGE_INPUT = 2
};

class CMenuPage
{
    friend class CMenu;

public:
    CMenuPage ( CClientManager* pManager, CMenu* pMenu, unsigned char ucType );
    ~CMenuPage ( void );

    void OnShow ( void );

    void SetIntegerInput ( bool bInteger );
    void SetFloatInput ( bool bFloat );

    void SetDescription ( const char* szDescription );

    void SetInput ( const char* szInput );
    void GetInput ( char* szBuffer, unsigned int uiSize );

    CMenuItem* AddItem ( MenuItemCallback pfnCallback );
    void AddItem ( CMenuItem* pItem );
    void RemoveItem ( CMenuItem* pItem );

    void GetTitle ( char* szBuffer, unsigned int uiSize );
    void SetTitle ( const char* szTitle );

    void SetEscapeCallback ( MenuPageCallback pfnCallback );
    void SetInputCallback ( MenuPageCallback pfnCallback );
    void SetSelectCallback ( MenuPageItemCallback pfnCallback );
    void SetMoveCallback ( MenuPageItemCallback pfnCallback );
    void SetShowCallback ( MenuPageCallback pfnCallback );

    unsigned char GetType ( void );

    CMenu* GetMenu ( void ) { return m_pMenu; }
    void SetMenu ( CMenu* pMenu );

    const char* GetString ( void );
    void SetString ( const char* szString );

    void Draw ( const CVector2D& vecPosition );

    void DeleteAll ( void );

    CMenuItem* First ( list < CMenuItem* > ::iterator& iter );
    CMenuItem* Next ( list < CMenuItem* > ::iterator& iter );

    CMenuItem* GetSelected ( void );
    int GetSelectedIndex ( void );
    void SelectIndex ( int iIndex );

    bool ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam );

private:
    CMenuItem* GetFirst ( CMenuItem** ppItem );

    CMenuItem* GetLast ( CMenuItem** ppItem );

    CMenuItem* GetNext ( CMenuItem** ppItem );
    CMenuItem* GetPrevious ( CMenuItem** ppItem );

    void Update ( void );

    void SelectNext ( unsigned int uiCount );
    void SelectPrevious ( unsigned int uiCount );
    void MoveUp ( void );
    void MoveDown ( void );

    CClientManager* m_pManager;
    char* m_szTitle;
    list < CMenuItem* > m_List;
    CMenuItem* m_pSelected;
    int m_iSelected;
    bool m_bUnknown1C;
    bool m_bMoving;
    int m_iCount;
    bool m_bCanRemove;
    MenuPageCallback m_pfnEscape;
    MenuPageCallback m_pfnInput;
    MenuPageItemCallback m_pfnSelect;
    MenuPageItemCallback m_pfnMove;
    MenuPageCallback m_pfnShow;
    int m_iRows;
    int m_iScroll;
    CMenu* m_pMenu;
    unsigned char m_ucType;
    char* m_szString;
    char m_szInput [ 260 ];
    char* m_szDescription;
    bool m_bInteger;
    bool m_bFloat;
    char m_szSearch [ 260 ];
    unsigned long m_ulLastSearch;
};

#endif
