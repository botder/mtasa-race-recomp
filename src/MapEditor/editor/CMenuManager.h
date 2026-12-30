#ifndef __CMenuManager_H
#define __CMenuManager_H

class CMenuManager
{
public:
    CMenuManager ( CClientManager* pManager );
    ~CMenuManager ( void );

    void Draw ( void );
    bool ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam );

    CMenu* Create ( void );
    void DeleteAll ( void );

private:
    CClientManager* m_pManager;
    list < CMenu* > m_List;
};

#endif
