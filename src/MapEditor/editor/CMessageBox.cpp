#include "StdInc.h"

CMessageBox::CMessageBox ( void )
{
    m_fViewportWidth = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportWidth () );
    m_fViewportHeight = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportHeight () );
    m_szText = NULL;
    m_ulEnd = 0;
    m_BackColor.A = 0;
    m_BackColor.B = 0;
    m_BackColor.G = 0;
    m_BackColor.R = 0;
    m_TextColor.A = 0;
    m_TextColor.B = 0;
    m_TextColor.G = 0;
    m_TextColor.R = 0;
}


CMessageBox::~CMessageBox ( void )
{
    if ( m_szText )
    {
        delete [] m_szText;
    }
}


void CMessageBox::Show ( const char* szText, unsigned long ulDuration, unsigned long ulBackColor, unsigned long ulTextColor, float fHeight )
{
    if ( m_szText )
    {
        delete [] m_szText;
        m_szText = NULL;
    }

    m_szText = new char [ strlen ( szText ) + 1 ];
    strcpy ( m_szText, szText );

    if ( ulDuration )
    {
        m_ulEnd = timeGetTime () + ulDuration;
    }
    else
    {
        m_ulEnd = 0;
    }

    m_BackColor.ulColor = ulBackColor;
    m_TextColor.ulColor = ulTextColor;
    m_iHeight = static_cast < int > ( fHeight * m_fViewportHeight );
    m_iTop = static_cast < int > ( m_fViewportHeight - m_iHeight + 2.0f );
    m_iBottom = m_iTop + m_iHeight;
    m_iFade = 0;
}


void CMessageBox::Draw ( void )
{
    unsigned long ulTime = timeGetTime ();
    unsigned char ucBackAlpha = m_BackColor.A;
    unsigned char ucTextAlpha = m_TextColor.A;

    if ( m_szText )
    {
        if ( m_ulEnd == 0 || m_ulEnd > ulTime || m_iFade < 15 )
        {
            if ( m_ulEnd <= ulTime && m_ulEnd != 0 )
            {
                m_iFade++;
            }

            UMessageColor BackColor;
            BackColor.A = ucBackAlpha - ( ucBackAlpha / 15 ) * m_iFade;
            BackColor.R = m_BackColor.R;
            BackColor.G = m_BackColor.G;
            BackColor.B = m_BackColor.B;
            UMessageColor TextColor;
            TextColor.A = ucTextAlpha - ( ucTextAlpha / 15 ) * m_iFade;
            TextColor.R = m_TextColor.R;
            TextColor.G = m_TextColor.G;
            TextColor.B = m_TextColor.B;

            g_pGame->GetHud ()->Draw2DPolygon ( 0, static_cast < float > ( m_iTop ), m_fViewportWidth, static_cast < float > ( m_iTop ), 0, static_cast < float > ( m_iBottom ), m_fViewportWidth, static_cast < float > ( m_iBottom ), BackColor.ulColor );
            g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( m_fViewportWidth * 0.03 ), m_iTop, static_cast < int > ( m_fViewportWidth - m_fViewportWidth * 0.06 ), static_cast < int > ( m_fViewportHeight ), TextColor.ulColor, m_szText, 1.0f, 1 );
        }
    }
}


bool CMessageBox::IsVisible ( void )
{
    if ( m_szText )
    {
        if ( m_ulEnd == 0 || m_ulEnd > timeGetTime () || m_iFade < 15 )
        {
            return true;
        }
    }

    return false;
}


void CMessageBox::SetVisible ( bool bVisible )
{
    if ( bVisible )
    {
        if ( m_szText )
        {
            if ( m_ulEnd == 0 || m_ulEnd > timeGetTime () || m_iFade < 15 )
            {
                m_ulEnd = timeGetTime ();
            }
        }
    }
    else
    {
        m_ulEnd = timeGetTime () - 1;
        m_iFade = 15;
    }
}


void CMessageBox::ShowAgain ( void )
{
    m_ulEnd = timeGetTime () + 5000;
    m_iFade = 0;
}
