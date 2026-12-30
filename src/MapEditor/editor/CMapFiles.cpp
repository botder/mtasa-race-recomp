#include "StdInc.h"


bool CMapFiles::SaveCurrent ( void )
{
    if ( m_szFilename )
    {
        return Save ( NULL );
    }

    return Save ( "untitled.map" );
}


CMapFiles::~CMapFiles ( void )
{
    New ();

    if ( m_pPage )
    {
        delete m_pPage;
    }
}


void CMapFiles::SetFilename ( const char* szFilename )
{
    New ();

    m_szFilename = new char [ strlen ( szFilename ) + 1 ];
    strcpy ( m_szFilename, szFilename );
}


bool CMapFiles::Load ( const char* szFilename )
{
    New ();

    m_szFilename = new char [ strlen ( szFilename ) + 1 ];
    strcpy ( m_szFilename, szFilename );

    char* szPath = new char [ strlen ( m_szFilename ) + MAX_PATH ];
    sprintf ( szPath, "%s\\maps\\%s", g_pEditor->GetModPath (), m_szFilename );
    bool bSuccess = m_pData->Load ( szPath );
    delete [] szPath;

    return bSuccess;
}


void CMapFiles::Callback_Load ( CMenuItem* pItem )
{
    if ( pItem )
    {
        const char* szFilename = pItem->GetText ();
        if ( szFilename )
        {
            if ( g_pEditor->GetMapFiles ()->Load ( szFilename ) )
            {
                g_pEditor->GetMenu ()->ResetHistory ();
                g_pEditor->GetMenu ()->SetPage ( g_pEditor->GetEditorPage () );
                g_pEditor->GetMessageBox ()->Show ( "Race loaded!", 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
            }
            else
            {
                g_pEditor->GetMessageBox ()->Show ( "Couldn't load race file!", 5000, 0xAA0000FF, 0xFF000000, 0.035f );
            }
        }
    }
}


void CMapFiles::List ( void )
{
    m_pPage->DeleteAll ();

    char szPath [ MAX_PATH ] = "";
    _snprintf ( szPath, MAX_PATH, "%s\\maps\\*.map", g_pEditor->GetModPath () );

    WIN32_FIND_DATA FindData;
    HANDLE hFind = FindFirstFile ( szPath, &FindData );
    if ( hFind != INVALID_HANDLE_VALUE )
    {
        do
        {
            CMenuItem* pItem = m_pPage->AddItem ( Callback_Load );
            pItem->SetText ( FindData.cFileName );
        }
        while ( FindNextFile ( hFind, &FindData ) );

        FindClose ( hFind );
        m_pMenu->SetPage ( m_pPage );
    }
    else
    {
        g_pEditor->GetMessageBox ()->Show ( "No maps to load. To load a map, place it in your mods\\map_editor\\maps folder.", 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }
}


CMapFiles::CMapFiles ( CClientManager* pManager, CEditorData* pData, CMenu* pMenu )
{
    m_pManager = pManager;
    m_pData = pData;
    m_pMenu = pMenu;
    m_szFilename = NULL;

    m_pPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pPage->SetTitle ( "Load race" );
}


bool CMapFiles::Exists ( const char* szFilename )
{
    char* szPath = new char [ strlen ( szFilename ) + MAX_PATH ];
    sprintf ( szPath, "%s\\maps\\%s", g_pEditor->GetModPath (), szFilename );

    WIN32_FIND_DATA FindData;
    HANDLE hFind = FindFirstFile ( szPath, &FindData );
    bool bExists = false;
    if ( hFind != INVALID_HANDLE_VALUE )
    {
        // The original uses the wrong function here
        bExists = true;
        CloseHandle ( hFind );
    }

    delete [] szPath;
    return bExists;
}


bool CMapFiles::Save ( const char* szFilename )
{
    if ( szFilename && strlen ( szFilename ) > 0 )
    {
        if ( m_szFilename )
        {
            delete [] m_szFilename;
        }

        m_szFilename = new char [ strlen ( szFilename ) + 1 ];
        strcpy ( m_szFilename, szFilename );
    }

    bool bSuccess = false;
    if ( m_szFilename )
    {
        char* szPath = new char [ strlen ( m_szFilename ) + MAX_PATH ];
        sprintf ( szPath, "%s\\maps\\%s", g_pEditor->GetModPath (), m_szFilename );
        bSuccess = m_pData->Save ( szPath );
        delete [] szPath;
    }

    char szMessage [ 520 ] = "";
    if ( bSuccess )
    {
        sprintf ( szMessage, "Race '%s' saved successfully", m_szFilename );
    }
    else
    {
        sprintf ( szMessage, "Race '%s' save failed!", m_szFilename );
    }

    g_pEditor->GetMessageBox ()->Show ( szMessage, 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
    return bSuccess;
}


void CMapFiles::New ( void )
{
    if ( m_szFilename )
    {
        m_pData->Reset ();
        delete [] m_szFilename;
        m_szFilename = NULL;
    }
}
