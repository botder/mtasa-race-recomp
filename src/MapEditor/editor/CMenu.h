#ifndef __CMenu_H
#define __CMenu_H

class CMenuPage;

class CMenu
{
public:
    CMenu ( CClientManager* pManager );
    ~CMenu ( void );

    void Draw ( void );
    char* GetPath ( char* szPath );

    int GetHistoryIndex ( void );
    void Back ( void );
    void ResetHistory ( void );

    CVector2D& GetPosition ( void ) { return m_vecPosition; }
    void SetPosition ( const CVector2D& vecPosition );

    bool IsTextInput ( void );
    bool ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam );

    CMenuPage* GetPage ( void ) { return m_pPage; }
    void SetPage ( CMenuPage* pPage );

    bool IsVisible ( void );
    void SetVisible ( bool bVisible );

private:
    CClientManager* m_pManager;
    CMenuPage* m_pPage;
    CVector2D m_vecPosition;
    bool m_bVisible;
    CMenuPage* m_pHistory [ 20 ];
    int m_iHistoryIndex;
};

#endif
