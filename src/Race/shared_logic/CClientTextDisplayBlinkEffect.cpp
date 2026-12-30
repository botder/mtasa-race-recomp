/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        shared_logic/CClientTextDisplayBlinkEffect.cpp
*  PURPOSE:     Text effect that moves the alpha up and down between two values
*
*****************************************************************************/

#include "StdInc.h"

CClientTextDisplayBlinkEffect::CClientTextDisplayBlinkEffect ( unsigned long ulTime, unsigned char ucMinimum, unsigned char ucMaximum )
{
    m_ulTime = ulTime;
    m_ucMinimum = ucMinimum;
    m_ucMaximum = ucMaximum;
    m_bDown = true;
    m_ulStartTime = 0;
}


void CClientTextDisplayBlinkEffect::DoPulse ( void )
{
    unsigned long ulCurrentTime = CClientTime::GetTime ();
    if ( ulCurrentTime >= m_ulStartTime + m_ulTime )
    {
        m_ulStartTime = ulCurrentTime;
        m_bDown = true;
    }

    // From the maximum to the minimum in the first half
    if ( m_bDown )
    {
        if ( ulCurrentTime > m_ulStartTime + m_ulTime / 2 )
        {
            m_bDown = false;
        }
        else
        {
            m_pTextDisplay->SetColorAlpha ( m_ucMaximum - static_cast < unsigned char > ( ( m_ucMaximum - m_ucMinimum ) * ( static_cast < float > ( ulCurrentTime - m_ulStartTime ) / static_cast < float > ( m_ulTime / 2 ) ) ) );
        }
    }

    // And back up in the second
    if ( !m_bDown )
    {
        float fRange = static_cast < float > ( m_ucMaximum - m_ucMinimum );
        m_pTextDisplay->SetColorAlpha ( m_ucMinimum + static_cast < unsigned char > ( static_cast < float > ( ulCurrentTime - ( m_ulStartTime - m_ulTime / 2 ) ) / static_cast < float > ( m_ulTime / 2 ) * fRange ) );
    }
}
