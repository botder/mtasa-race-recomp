#ifndef __CMapFiles_H
#define __CMapFiles_H

class CMapFiles
{
public:
    CMapFiles ( CClientManager* pManager, CEditorData* pData, CMenu* pMenu );
    ~CMapFiles ( void );

    bool Exists ( const char* szFilename );
    bool Save ( const char* szFilename );
    void New ( void );
    bool SaveCurrent ( void );
    const char* GetFilename ( void ) { return m_szFilename; }
    void SetFilename ( const char* szFilename );
    bool Load ( const char* szFilename );
    void List ( void );

private:
    static void Callback_Load ( CMenuItem* pItem );

    CClientManager* m_pManager;
    CEditorData* m_pData;
    CMenu* m_pMenu;
    char* m_szFilename;
    CMenuPage* m_pPage;
};

#endif
