#include "StdInc.h"

void CClientTextDisplay::SetCaption ( const char* szCaption )
{
    if ( m_szCaption )
    {
        delete [] m_szCaption;
        m_szCaption = NULL;
    }

    if ( szCaption )
    {
        m_szCaption = new char [ strlen ( szCaption ) + 1 ];
        strcpy ( m_szCaption, szCaption );
    }
}


void CClientTextDisplay::SetColorAlpha ( unsigned char ucAlpha )
{
    unsigned char ucRGBA [ 4 ];
    ucRGBA [ 2 ] = static_cast < unsigned char > ( m_ulColor );
    ucRGBA [ 1 ] = static_cast < unsigned char > ( m_ulColor >> 8 );
    ucRGBA [ 0 ] = static_cast < unsigned char > ( m_ulColor >> 16 );
    ucRGBA [ 3 ] = ucAlpha;
    m_ulColor = ( ( ( ( ( ucRGBA [ 3 ] << 8 ) | ucRGBA [ 0 ] ) << 8 ) | ucRGBA [ 1 ] ) << 8 ) | ucRGBA [ 2 ];
}


void CClientTextDisplay::RemoveEffects ( void )
{
    list < CClientTextDisplayEffect* > ::iterator iter = m_Effects.begin ();
    for ( ; iter != m_Effects.end (); iter++ )
    {
        delete *iter;
    }

    m_Effects.clear ();
}


CClientTextDisplay::~CClientTextDisplay ( void )
{
    m_pManager->RemoveFromList ( this );
    RemoveEffects ();

    if ( m_szCaption )
    {
        delete [] m_szCaption;
    }
}


void CClientTextDisplay::Render ( bool bPulseEffects )
{
    if ( bPulseEffects )
    {
        bool bRemoved = false;
        list < CClientTextDisplayEffect* > ::iterator iter = m_Effects.begin ();
        for ( ; iter != m_Effects.end (); iter++ )
        {
            (*iter)->DoPulse ();

            if ( (*iter)->m_bDeleteMe && !(*iter)->m_bNeverDelete )
            {
                delete *iter;
                *iter = NULL;
                bRemoved = true;
            }
        }

        if ( bRemoved )
        {
            m_Effects.remove ( NULL );
        }
    }

    if ( m_bVisible && m_szCaption )
    {
        if ( m_b3D )
        {
            g_pCore->GetGraphics ()->DrawText3D ( m_vecPosition.fX, m_vecPosition.fY, m_vecPosition.fZ, m_ulColor, m_szCaption, m_fScale );
        }
        else
        {
            unsigned int uiWidth = g_pCore->GetGraphics ()->GetViewportWidth ();
            unsigned int uiHeight = g_pCore->GetGraphics ()->GetViewportHeight ();

            // Centered text gets its position as an empty rectangle
            if ( m_ulFormat & DT_CENTER )
            {
                int iX = static_cast < int > ( uiWidth * m_vecPosition.fX );
                int iY = static_cast < int > ( uiHeight * m_vecPosition.fY );
                g_pCore->GetGraphics ()->DrawText ( iX, iY, iX, iY, m_ulColor, m_szCaption, m_fScale, m_ulFormat );
            }
            else
            {
                g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( uiWidth * m_vecPosition.fX ), static_cast < int > ( uiHeight * m_vecPosition.fY ), uiWidth, uiHeight, m_ulColor, m_szCaption, m_fScale, m_ulFormat );
            }
        }
    }
}


CClientTextDisplay::CClientTextDisplay ( CClientTextDisplayManager* pManager, bool b3D )
{
    m_pManager = pManager;
    m_b3D = b3D;
    m_szCaption = NULL;
    m_ulExpirationTime = 0;
    m_bVisible = true;
    m_fScale = 1.0f;
    m_ulColor = 0xFFFFFFFF;
    m_ulFormat = 0;
}


void CClientTextDisplay::ApplyEffect ( CClientTextDisplayEffect* pEffect )
{
    if ( pEffect )
    {
        pEffect->m_pTextDisplay = this;
        m_Effects.push_back ( pEffect );
    }
}
