#ifndef __CMenuItem_H
#define __CMenuItem_H

class CMenuItem;
class CMenuPage;

typedef void (*MenuItemCallback) ( CMenuItem* pItem );

class CMenuItem
{
    friend class CMenuPage;

public:
    CMenuItem ( CClientManager* pManager, MenuItemCallback pfnCallback );
    ~CMenuItem ( void );

    void Select ( void );
    void Draw ( const CVector2D& vecPosition, unsigned long ulColor );

    const char* GetText ( void );
    void GetText ( char* szBuffer, unsigned int uiSize );
    void SetText ( const char* szText );

    bool IsSelected ( void );
    void SetSelected ( bool bSelected );

    bool IsVisible ( void );

    void* GetData ( void );
    void SetData ( void* pData );

    const char* GetString ( void );
    void SetString ( const char* szString );

    CMenuPage* GetPage ( void ) { return m_pPage; }
    void SetPage ( CMenuPage* pPage );

private:
    CClientManager* m_pManager;
    MenuItemCallback m_pfnCallback;
    CMenuPage* m_pPage;
    char* m_szText;
    bool m_bSelected;
    void* m_pData;
    char* m_szString;
    bool m_bVisible;
};

#endif
