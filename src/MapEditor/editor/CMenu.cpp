#include "StdInc.h"

CMenu::CMenu ( CClientManager* pManager )
{
    m_pManager = pManager;
    m_pPage = NULL;
    m_vecPosition = CVector2D ( 0, 0 );
    m_bVisible = true;
    m_iHistoryIndex = -1;
    memset ( m_pHistory, 0, 16 );
}


CMenu::~CMenu ( void )
{
}


void CMenu::Draw ( void )
{
    if ( m_pPage && m_bVisible )
    {
        m_pPage->Draw ( m_vecPosition );
    }
}


char* CMenu::GetPath ( char* szPath )
{
    if ( szPath )
    {
        char szTitle [ 255 ] = "";

        unsigned int i = 0;
        if ( m_iHistoryIndex > 3 )
        {
            i = m_iHistoryIndex - 3;
            sprintf ( szPath, "... " );
        }

        for ( int n = i; n <= m_iHistoryIndex; n++ )
        {
            #define i n
            if ( m_pHistory [ i ] )
            {
                m_pHistory [ i ]->GetTitle ( szTitle, 255 );
                if ( i == m_iHistoryIndex )
                {
                    sprintf ( szPath, "%s %s", szPath, szTitle );
                }
                else
                {
                    sprintf ( szPath, "%s %s > ", szPath, szTitle );
                }
            }
        }

    }

    return szPath;
}


int CMenu::GetHistoryIndex ( void )
{
    return m_iHistoryIndex;
}


void CMenu::Back ( void )
{
    if ( m_iHistoryIndex > 0 )
    {
        m_iHistoryIndex--;
        m_pPage = m_pHistory [ m_iHistoryIndex ];
        if ( m_pPage )
        {
            m_pPage->OnShow ();
        }
    }
}


void CMenu::ResetHistory ( void )
{
    for ( int i = 0; i < 19; i++ )
    {
        m_pHistory [ i ] = NULL;
    }

    m_iHistoryIndex = -1;
}


void CMenu::SetPosition ( const CVector2D& vecPosition )
{
    m_vecPosition = vecPosition;
}


bool CMenu::IsTextInput ( void )
{
    if ( m_pPage )
    {
        return m_pPage->GetType () == MENUPAGE_INPUT;
    }

    return false;
}


bool CMenu::ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam )
{
    if ( m_bVisible && m_pPage )
    {
        if ( uMsg == WM_KEYDOWN && wParam == VK_ESCAPE )
        {
            m_pPage->m_szInput [ 0 ] = 0;
            m_pPage->m_bMoving = false;
            if ( m_pPage->m_pfnEscape )
            {
                m_pPage->m_pfnEscape ( m_pPage );
            }

            Back ();
            return true;
        }

        return m_pPage->ProcessMessage ( uMsg, wParam, lParam );
    }

    return false;
}


void CMenu::SetPage ( CMenuPage* pPage )
{
    if ( pPage )
    {
        m_iHistoryIndex++;
        if ( m_iHistoryIndex == 20 )
        {
            for ( int i = 0; i < 19; i++ )
            {
                m_pHistory [ i ] = m_pHistory [ i + 1 ];
            }

            m_iHistoryIndex = 19;
        }

        m_pHistory [ m_iHistoryIndex ] = pPage;
        m_pPage = pPage;
        m_pPage->OnShow ();
    }
    else
    {
        ResetHistory ();
        m_pPage = NULL;
    }
}


bool CMenu::IsVisible ( void )
{
    return m_bVisible;
}


void CMenu::SetVisible ( bool bVisible )
{
    m_bVisible = bVisible;
}
