#ifndef __CObjectBrowser_H
#define __CObjectBrowser_H

typedef void (*ObjectBrowserCallback) ( unsigned short usModelID );

enum
{
    BROWSER_OBJECTS = 0,
    BROWSER_VEHICLES = 1
};

class CObjectBrowser
{
public:
    CObjectBrowser ( CClientManager* pManager );
    ~CObjectBrowser ( void );

    void DoPulse ( void );
    void Render ( void );

    bool Show ( CMenu* pMenu, const char* szFilename, int iType, const char* szTitle );
    void Hide ( void );
    bool IsActive ( void );

    void SetVehicleCallback ( ObjectBrowserCallback pfnCallback );

    const char* GetError ( void ) { return m_szError; }

private:
    static void Callback_Escape ( CMenuPage* pPage );
    static void Callback_Item ( CMenuItem* pItem );
    static void Callback_Select ( CMenuPage* pPage, CMenuItem* pItem );

    bool ParseLine ( const char* szLine, int iLine );
    bool Load ( const char* szFilename );

    CClientManager* m_pManager;
    CMenu* m_pMenu;
    CMenuPage* m_pPage;
    bool m_bActive;
    char* m_szFilename;
    char m_szError [ 128 ];
    CClientObject* m_pObject;
    CClientVehicle* m_pVehicle;
    ObjectBrowserCallback m_pfnVehicle;
    int m_iRotation;
    float m_fViewportWidth;
    float m_fViewportHeight;
    int m_iType;
    int m_iLastSelected;
    char m_szLastFilename [ 260 ];
};

#endif
