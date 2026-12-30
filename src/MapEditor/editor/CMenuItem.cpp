#include "StdInc.h"

CMenuItem::CMenuItem ( CClientManager* pManager, MenuItemCallback pfnCallback )
{
    m_pManager = pManager;
    m_pfnCallback = pfnCallback;
    m_pPage = NULL;
    m_szText = NULL;
    m_szString = NULL;
    m_bSelected = false;
    m_pData = NULL;
    m_bVisible = true;
}


void CMenuItem::Select ( void )
{
    if ( m_pfnCallback )
    {
        m_pfnCallback ( this );
    }
}


void CMenuItem::Draw ( const CVector2D& vecPosition, unsigned long ulColor )
{
    float fWidth = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportWidth () );
    float fHeight = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportHeight () );

    int iBottom = static_cast < int > ( ( vecPosition.fY + 0.0225f ) * fWidth );
    int iTop = static_cast < int > ( fWidth * vecPosition.fY );

    unsigned long ulTextColor = 0xFFAAAAAA;
    unsigned long ulBackColor = 0x99800000;
    if ( m_bSelected )
    {
        ulTextColor = 0xFFFFFFFF;
        ulBackColor = 0x99AA5050;
    }

    if ( ulColor )
    {
        ulBackColor = ulColor;
    }

    if ( m_szText )
    {
        g_pGame->GetHud ()->Draw2DPolygon ( 0, static_cast < float > ( iTop ), fWidth, static_cast < float > ( iTop ), 0, static_cast < float > ( iBottom ), fWidth, static_cast < float > ( iBottom ), ulBackColor );
        g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( fWidth * vecPosition.fX ), iTop + 1, static_cast < int > ( fWidth ), static_cast < int > ( fHeight ), ulTextColor, m_szText, 1.0f, 1 );
    }
}


void CMenuItem::GetText ( char* szBuffer, unsigned int uiSize )
{
    if ( szBuffer )
    {
        if ( m_szText )
        {
            memset ( szBuffer, 0, uiSize );
            strncpy ( szBuffer, m_szText, uiSize - 1 );
        }
        else if ( uiSize > 0 )
        {
            szBuffer [ 0 ] = 0;
        }
    }
}


const char* CMenuItem::GetText ( void )
{
    return m_szText;
}


void* CMenuItem::GetData ( void )
{
    return m_pData;
}


const char* CMenuItem::GetString ( void )
{
    return m_szString;
}


void CMenuItem::SetSelected ( bool bSelected )
{
    m_bSelected = bSelected;
}


bool CMenuItem::IsSelected ( void )
{
    return m_bSelected;
}


bool CMenuItem::IsVisible ( void )
{
    return m_bVisible;
}


void CMenuItem::SetData ( void* pData )
{
    m_pData = pData;
}


void CMenuItem::SetString ( const char* szString )
{
    if ( m_szString )
    {
        delete [] m_szString;
        m_szString = NULL;
    }

    if ( szString )
    {
        m_szString = new char [ strlen ( szString ) + 1 ];
        strcpy ( m_szString, szString );
    }
}


CMenuItem::~CMenuItem ( void )
{
    if ( m_pPage )
    {
        m_pPage->RemoveItem ( this );
    }

    if ( m_szText )
    {
        delete [] m_szText;
    }

    if ( m_szString )
    {
        delete [] m_szString;
    }
}


void CMenuItem::SetPage ( CMenuPage* pPage )
{
    if ( m_pPage )
    {
        m_pPage->RemoveItem ( this );
    }

    if ( pPage )
    {
        pPage->AddItem ( this );
        m_pPage = pPage;
    }
}


void CMenuItem::SetText ( const char* szText )
{
    if ( m_szText )
    {
        delete [] m_szText;
        m_szText = NULL;
    }

    if ( szText )
    {
        m_szText = new char [ strlen ( szText ) + 1 ];
        strcpy ( m_szText, szText );
    }
}
