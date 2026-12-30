#include "StdInc.h"

CClientVote::CClientVote ( void )
{
    m_ulStartTime = 0;
    m_ulExpirationTime = 0;
    m_bActive = false;
    m_bVoted = false;
    m_bVotePending = false;
    m_ulVote = 0;
    m_bAllowedToVote = true;
    memset ( m_szTitle, 0, sizeof ( m_szTitle ) );
    memset ( m_szOptionsText, 0, sizeof ( m_szOptionsText ) );
    memset ( m_szFooter, 0, sizeof ( m_szFooter ) );
    memset ( m_szOptions, 0, sizeof ( m_szOptions ) );
}


void CClientVote::Stop ( void )
{
    m_bActive = false;
    m_bVoted = false;
    m_bVotePending = false;
    m_ulStartTime = 0;
    m_ulExpirationTime = 0;
}


bool CClientVote::HasVoted ( void )
{
    if ( m_bVoted && m_bVotePending )
    {
        m_bVotePending = false;
        return true;
    }

    return false;
}


void CClientVote::Vote ( unsigned long ulOption )
{
    if ( !m_bVoted && ulOption < m_uiLines )
    {
        m_ulVote = ulOption;
        m_bVoted = true;
        m_bVotePending = true;
        _snprintf ( m_szFooter, 128, "You voted for number %u", ulOption + 1 );
    }
}


void CClientVote::Clear ( void )
{
    for ( unsigned int i = 0; i < 10; i++ )
    {
        if ( m_szOptions [ i ] )
        {
            delete [] m_szOptions [ i ];
            m_szOptions [ i ] = NULL;
        }
    }
}


unsigned int CClientVote::GetOptionsText ( char* szBuffer )
{
    szBuffer [ 0 ] = 0;
    szBuffer [ 511 ] = 0;

    unsigned int uiCount = 0;
    char szNumber [ 33 ];
    for ( unsigned int i = 0; i < 10; i++ )
    {
        if ( m_szOptions [ i ] )
        {
            strncat ( szBuffer, itoa ( ++uiCount, szNumber, 10 ), 511 );
            strncat ( szBuffer, ". ", 511 );
            strncat ( szBuffer, m_szOptions [ i ], 511 );
            strncat ( szBuffer, "\n", 511 );
        }
    }

    return uiCount;
}


void CClientVote::DoPulse ( void )
{
    if ( m_bActive )
    {
        if ( CClientTime::GetTime () > m_ulExpirationTime )
        {
            Stop ();
            return;
        }

        char szText [ 256 ];
        _snprintf ( szText, 256, "%s\n%sTime remaining: %u\n%s", m_szTitle, m_szOptionsText, ( m_ulExpirationTime - CClientTime::GetTime () ) / 1000, m_szFooter );

        float fBoxHeight = ( m_uiLines + 3 ) * 0.023f;
        float fWidth = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportWidth () );
        float fHeight = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportHeight () );

        g_pGame->GetHud ()->Draw2DPolygon ( 0, fHeight * 0.3f, fWidth * 0.3f, fHeight * 0.3f, 0, ( fBoxHeight + 0.3f ) * fHeight, fWidth * 0.3f, ( fBoxHeight + 0.3f ) * fHeight, 0x78000000 );
        g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( fWidth * 0.02 ), static_cast < int > ( fHeight * 0.3f ), static_cast < int > ( fWidth * 0.3f ), static_cast < int > ( fHeight ), 0xFFFFFFFF, szText, 1.0f, 0 );
    }
}


bool CClientVote::ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam )
{
    if ( m_bActive && uMsg == WM_KEYDOWN && !m_bVoted && m_bAllowedToVote )
    {
        if ( wParam >= '1' && wParam <= '9' )
        {
            Vote ( wParam - '1' );
        }
        else if ( wParam >= VK_NUMPAD1 && wParam <= VK_NUMPAD9 )
        {
            Vote ( wParam - VK_NUMPAD1 );
        }
    }

    return false;
}


void CClientVote::Start ( const char* szTitle, unsigned long ulTime )
{
    m_bActive = true;
    m_bVoted = false;
    m_bVotePending = false;
    m_ulStartTime = CClientTime::GetTime ();
    m_ulExpirationTime = m_ulStartTime + ulTime;

    strncpy ( m_szTitle, szTitle, 128 );
    if ( m_bAllowedToVote )
    {
        strcpy ( m_szFooter, "Use the numeric keys to vote" );
    }
    else
    {
        strcpy ( m_szFooter, "You're not allowed to vote" );
    }

    m_uiLines = GetOptionsText ( m_szOptionsText );
}


bool CClientVote::AddOption ( const char* szOption )
{
    for ( unsigned int i = 0; i < 10; i++ )
    {
        if ( !m_szOptions [ i ] )
        {
            m_szOptions [ i ] = new char [ strlen ( szOption ) + 1 ];
            strcpy ( m_szOptions [ i ], szOption );
            return true;
        }
    }

    return false;
}
