#include "StdInc.h"

CClientScreenshot::CClientScreenshot ( const char* szPath, bool bEcho, CClientTextDisplayManager* pDisplayManager )
{
    m_bEcho = bEcho;
    m_pDisplayManager = pDisplayManager;
    m_lLastTime = 0;
    strncpy ( m_szPath, szPath, MAX_PATH );
}


void CClientScreenshot::Take ( void )
{
    char szFileName [ MAX_PATH ] = { 0 };
    char szSearch [ MAX_PATH ] = { 0 };
    char szFormat [ MAX_PATH ] = { 0 };
    int iNumber = 1;

    _snprintf ( szSearch, MAX_PATH, "%s\\*.jpg", m_szPath );
    _snprintf ( szFormat, MAX_PATH, "%s\\mta-screen%s04d.jpg", m_szPath, "%" );

    // Start with the number of screenshots
    WIN32_FIND_DATA FindData;
    HANDLE hFind = FindFirstFile ( szSearch, &FindData );
    if ( hFind != INVALID_HANDLE_VALUE )
    {
        iNumber++;
        while ( FindNextFile ( hFind, &FindData ) )
        {
            iNumber++;
        }

        FindClose ( hFind );
    }

    // Take the next number if the file exists
    sprintf ( szFileName, szFormat, iNumber );
    hFind = FindFirstFile ( szFileName, &FindData );
    if ( hFind != INVALID_HANDLE_VALUE )
    {
        iNumber++;
        sprintf ( szFileName, szFormat, iNumber );
        while ( FindNextFile ( hFind, &FindData ) )
        {
            iNumber++;
            sprintf ( szFileName, szFormat, iNumber );
        }

        FindClose ( hFind );
    }

    g_pGame->TakeScreenshot ( szFileName );

    if ( m_bEcho )
    {
        g_pCore->ConsolePrintf ( "* Screenshot taken: '%s'", szFileName );
    }
    else if ( m_pDisplayManager )
    {
        char szCaption [ 256 ] = { 0 };
        sprintf ( szCaption, "Screenshot taken: '%s'", szFileName );

        CClientTextDisplay* pTextDisplay = m_pDisplayManager->Create ( szCaption );
        if ( pTextDisplay )
        {
            pTextDisplay->SetExpiration ( CClientTime::GetTime () + 2000 );
            pTextDisplay->SetPosition ( CVector ( 0.5f, 0.5f, 0 ) );
            pTextDisplay->SetFormat ( DT_CENTER );
            pTextDisplay->ApplyEffect ( new CClientTextDisplayFadeEffect ( 500, CClientTextDisplayFadeEffect::FADE_OUT ) );
        }
    }
}


void CClientScreenshot::DoPulse ( void )
{
    if ( GetAsyncKeyState ( VK_F11 ) && g_pGame->GetSystemState () == 9 )
    {
        if ( time ( NULL ) > m_lLastTime + 1 )
        {
            Take ();
            m_lLastTime = time ( NULL );
        }
    }
}
