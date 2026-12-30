#include "StdInc.h"

CClientTextDisplayFadeEffect::CClientTextDisplayFadeEffect ( unsigned long ulFadeTime, unsigned int uiType )
{
    m_ulStartTime = CClientTime::GetTime ();
    m_ulFadeTime = ulFadeTime;

    if ( uiType == FADE_BOTH )
    {
        m_bFadeIn = true;
        m_bFadeOut = true;
    }
    else
    {
        m_bFadeIn = ( uiType & FADE_IN ) != 0;
        m_bFadeOut = ( uiType & FADE_OUT ) != 0;
    }
}


void CClientTextDisplayFadeEffect::DoPulse ( void )
{
    unsigned long ulCurrentTime = CClientTime::GetTime ();
    m_pTextDisplay->SetColorAlpha ( 255 );

    if ( m_bFadeIn && m_ulStartTime + m_ulFadeTime > ulCurrentTime )
    {
        m_pTextDisplay->SetColorAlpha ( static_cast < unsigned char > ( static_cast < float > ( ulCurrentTime - m_ulStartTime ) / static_cast < float > ( m_ulFadeTime ) * 255.0f ) );
    }

    if ( m_bFadeOut && m_pTextDisplay->GetExpiration () - m_ulFadeTime < ulCurrentTime )
    {
        m_pTextDisplay->SetColorAlpha ( static_cast < unsigned char > ( static_cast < float > ( m_pTextDisplay->GetExpiration () - ulCurrentTime ) / static_cast < float > ( m_ulFadeTime ) * 255.0f ) );
    }
}
