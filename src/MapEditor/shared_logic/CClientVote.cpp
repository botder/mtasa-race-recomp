#include "StdInc.h"

CClientVote::CClientVote ( void )
{
    m_ulUnknown0 = 0;
    m_ulExpirationTime = 0;
    m_bActive = false;
    m_bUnknownA = false;
    m_bUnknownB = false;
    m_ulUnknownC = 0;
    m_bUnknown9 = true;
    memset ( m_szTitle, 0, sizeof ( m_szTitle ) );
    memset ( m_szOptions, 0, sizeof ( m_szOptions ) );
    memset ( m_szFooter, 0, sizeof ( m_szFooter ) );
    memset ( m_ulUnknown318, 0, sizeof ( m_ulUnknown318 ) );
}


void CClientVote::DoPulse ( void )
{
    if ( m_bActive )
    {
        if ( CClientTime::GetTime () > m_ulExpirationTime )
        {
            Clear ();
            return;
        }

        char szText [ 256 ];
        _snprintf ( szText, 256, "%s\n%sTime remaining: %u\n%s", m_szTitle, m_szOptions, ( m_ulExpirationTime - CClientTime::GetTime () ) / 1000, m_szFooter );

        float fBoxHeight = ( m_uiLines + 3 ) * 0.023f;
        float fWidth = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportWidth () );
        float fHeight = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportHeight () );

        g_pGame->GetHud ()->Draw2DPolygon ( 0, fHeight * 0.3f, fWidth * 0.3f, fHeight * 0.3f, 0, ( fBoxHeight + 0.3f ) * fHeight, fWidth * 0.3f, ( fBoxHeight + 0.3f ) * fHeight, 0x78000000 );
        g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( fWidth * 0.02 ), static_cast < int > ( fHeight * 0.3f ), static_cast < int > ( fWidth * 0.3f ), static_cast < int > ( fHeight ), 0xFFFFFFFF, szText, 1.0f, 0 );
    }
}
