#include "StdInc.h"


void CMenuPage::OnShow ( void )
{
    if ( m_pfnShow )
    {
        m_pfnShow ( this );
    }

    if ( m_pfnSelect && m_pSelected )
    {
        m_pfnSelect ( this, m_pSelected );
    }
}


void CMenuPage::SetIntegerInput ( bool bInteger )
{
    m_bInteger = bInteger;
    m_bFloat = false;
}


void CMenuPage::SetFloatInput ( bool bFloat )
{
    m_bFloat = bFloat;
    m_bInteger = false;
}


void CMenuPage::SetDescription ( const char* szDescription )
{
    if ( m_szDescription )
    {
        delete m_szDescription;
        m_szDescription = NULL;
    }

    if ( szDescription )
    {
        m_szDescription = new char [ strlen ( szDescription ) + 1 ];
        strcpy ( m_szDescription, szDescription );
    }
}


void CMenuPage::SetInput ( const char* szInput )
{
    memset ( m_szInput, 0, sizeof ( m_szInput ) );
    if ( szInput )
    {
        strcpy ( m_szInput, szInput );
    }
}


void CMenuPage::GetInput ( char* szBuffer, unsigned int uiSize )
{
    if ( szBuffer )
    {
        if ( m_szInput )
        {
            memset ( szBuffer, 0, uiSize );
            strncpy ( szBuffer, m_szInput, uiSize - 1 );
        }
        else if ( uiSize > 0 )
        {
            szBuffer [ 0 ] = 0;
        }
    }
}


CMenuItem* CMenuPage::AddItem ( MenuItemCallback pfnCallback )
{
    if ( m_ucType != MENUPAGE_INPUT )
    {
        CMenuItem* pItem = new CMenuItem ( m_pManager, pfnCallback );
        pItem->SetPage ( this );
        return pItem;
    }

    return NULL;
}


void CMenuPage::GetTitle ( char* szBuffer, unsigned int uiSize )
{
    if ( szBuffer )
    {
        if ( m_szTitle )
        {
            memset ( szBuffer, 0, uiSize );
            strncpy ( szBuffer, m_szTitle, uiSize - 1 );
        }
        else if ( uiSize > 0 )
        {
            szBuffer [ 0 ] = 0;
        }
    }
}


void CMenuPage::SetTitle ( const char* szTitle )
{
    if ( m_szTitle )
    {
        delete m_szTitle;
        m_szTitle = NULL;
    }

    if ( szTitle )
    {
        m_szTitle = new char [ strlen ( szTitle ) + 1 ];
        strcpy ( m_szTitle, szTitle );
    }
}


void CMenuPage::SetEscapeCallback ( MenuPageCallback pfnCallback )
{
    m_pfnEscape = pfnCallback;
}


void CMenuPage::SetInputCallback ( MenuPageCallback pfnCallback )
{
    m_pfnInput = pfnCallback;
}


void CMenuPage::SetSelectCallback ( MenuPageItemCallback pfnCallback )
{
    m_pfnSelect = pfnCallback;
}


void CMenuPage::SetMoveCallback ( MenuPageItemCallback pfnCallback )
{
    m_pfnMove = pfnCallback;
}


void CMenuPage::SetShowCallback ( MenuPageCallback pfnCallback )
{
    m_pfnShow = pfnCallback;
}


unsigned char CMenuPage::GetType ( void )
{
    return m_ucType;
}


const char* CMenuPage::GetString ( void )
{
    return m_szString;
}


void CMenuPage::SetString ( const char* szString )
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


void CMenuPage::Draw ( const CVector2D& vecPosition )
{
    float fWidth = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportWidth () );
    float fHeight = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportHeight () );
    float fLineHeight = fHeight * 0.0225f;
    int iTitleHeight = static_cast < int > ( fLineHeight + 10.0f );
    CVector2D vecItem = vecPosition;

    if ( m_szTitle )
    {
        g_pGame->GetHud ()->Draw2DPolygon ( 0, 0, fWidth, 0, 0, static_cast < float > ( iTitleHeight ), fWidth, static_cast < float > ( iTitleHeight ), 0xFF800000 );

        char szPath [ 255 ] = "";
        m_pMenu->GetPath ( szPath );
        g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( vecItem.fX * fWidth ), static_cast < int > ( vecItem.fY * fHeight + 0.01 ), static_cast < int > ( fWidth ), static_cast < int > ( fHeight ), 0xFFFFFFFF, szPath, 1.0f, 0 );
    }

    if ( m_ucType != MENUPAGE_INPUT )
    {
        char szCount [ 32 ];
        sprintf ( szCount, "%i/%i ", m_iSelected + 1, m_List.size () );
        g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( vecItem.fX * fWidth - 4.0f ), static_cast < int > ( vecItem.fY * fHeight ), static_cast < int > ( fWidth - 30.0f ), static_cast < int > ( fHeight ), 0xFFFFFFFF, szCount, 1.0f, 2 );

        vecItem.fY += static_cast < float > ( iTitleHeight ) / fWidth - 0.005f;

        int i = 0;
        list < CMenuItem* > ::iterator iter = m_List.begin ();
        for ( ; iter != m_List.end (); iter++ )
        {
            if ( i >= m_iScroll && i < m_iRows + m_iScroll && (*iter)->IsVisible () )
            {
                if ( m_bMoving && (*iter)->IsSelected () )
                {
                    (*iter)->Draw ( vecItem, 0x990000FF );
                }
                else
                {
                    (*iter)->Draw ( vecItem, 0 );
                }

                vecItem.fY += 0.0225f;
            }

            if ( (*iter)->IsVisible () )
            {
                i++;
            }
        }

        // Arrows for the items that do not fit
        if ( m_iScroll > 0 )
        {
            g_pGame->GetHud ()->Draw2DPolygon ( fWidth - 10.0f, static_cast < float > ( iTitleHeight + 4 ), fWidth - 10.0f, static_cast < float > ( iTitleHeight + 4 ), fWidth - 15.0f, static_cast < float > ( iTitleHeight + 12 ), fWidth - 5.0f, static_cast < float > ( iTitleHeight + 12 ), 0x9900FFFF );
        }

        if ( m_iRows + m_iScroll < m_iCount )
        {
            vecItem.fY += 0.032500000894069674;
            g_pGame->GetHud ()->Draw2DPolygon ( fWidth - 15.0f, vecItem.fY * fHeight, fWidth - 5.0f, vecItem.fY * fHeight, fWidth - 10.0f, vecItem.fY * fHeight + 8.0f, fWidth - 10.0f, vecItem.fY * fHeight + 8.0f, 0x9900FFFF );
        }
    }
    else
    {
        int iBottom = static_cast < int > ( fLineHeight * 2.0f + static_cast < float > ( iTitleHeight ) );
        g_pGame->GetHud ()->Draw2DPolygon ( 0, static_cast < float > ( iTitleHeight ), fWidth, static_cast < float > ( iTitleHeight ), 0, static_cast < float > ( iBottom ), fWidth, static_cast < float > ( iBottom ), 0x99800000 );

        g_pCore->GetGraphics ()->BeginDrawing ();

        if ( m_szDescription )
        {
            g_pCore->GetGraphics ()->DrawText ( 0, iTitleHeight, static_cast < int > ( fWidth - 30.0f ), iBottom, 0xFFFFFFFF, m_szDescription, 1.0f, 1 );
        }

        if ( m_szInput )
        {
            g_pCore->GetGraphics ()->DrawText ( 0, static_cast < int > ( static_cast < float > ( iTitleHeight ) + fLineHeight ), static_cast < int > ( fWidth - 30.0f ), iBottom, 0xFFFFFFFF, m_szInput, 1.0f, 1 );
        }

        g_pCore->GetGraphics ()->EndDrawing ();
    }
}


void CMenuPage::DeleteAll ( void )
{
    m_iSelected = 0;
    m_iScroll = 0;
    m_pSelected = NULL;
    m_bMoving = false;

    // The items must not remove themselves while the list is walked
    m_bCanRemove = false;

    list < CMenuItem* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( *iter )
        {
            delete *iter;
        }
    }

    m_List.clear ();
    m_iCount = 0;
    m_bCanRemove = true;
}


CMenuItem* CMenuPage::First ( list < CMenuItem* > ::iterator& iter )
{
    if ( m_List.size () > 0 )
    {
        iter = m_List.begin ();
        return *m_List.begin ();
    }

    return NULL;
}


CMenuItem* CMenuPage::Next ( list < CMenuItem* > ::iterator& iter )
{
    iter++;
    if ( iter != m_List.end () )
    {
        return *iter;
    }

    return NULL;
}


CMenuPage::~CMenuPage ( void )
{
    DeleteAll ();

    if ( m_szTitle )
    {
        delete [] m_szTitle;
    }

    if ( m_szDescription )
    {
        delete [] m_szDescription;
    }
}


void CMenuPage::RemoveItem ( CMenuItem* pItem )
{
    if ( pItem && m_bCanRemove )
    {
        m_List.remove ( pItem );
        if ( m_iCount >= 0 )
        {
            m_iCount--;
        }
    }
}


CMenuItem* CMenuPage::GetNext ( CMenuItem** ppItem )
{
    if ( ppItem )
    {
        if ( !*ppItem )
        {
            return GetFirst ( ppItem );
        }

        CMenuItem* pItem = NULL;
        list < CMenuItem* > ::iterator iter = m_List.begin ();
        for ( ; iter != m_List.end (); iter++ )
        {
            pItem = *iter;
            if ( *ppItem == pItem )
            {
                break;
            }
        }

        if ( pItem )
        {
            iter++;
            if ( iter != m_List.end () )
            {
                *ppItem = *iter;
                return *iter;
            }
        }

        *ppItem = NULL;
        return NULL;
    }

    return NULL;
}


CMenuItem* CMenuPage::GetPrevious ( CMenuItem** ppItem )
{
    if ( ppItem )
    {
        if ( !*ppItem )
        {
            return GetLast ( ppItem );
        }

        CMenuItem* pItem = NULL;
        list < CMenuItem* > ::reverse_iterator iter = m_List.rbegin ();
        for ( ; iter != m_List.rend (); iter++ )
        {
            pItem = *iter;
            if ( *ppItem == pItem )
            {
                break;
            }
        }

        if ( pItem )
        {
            iter++;
            if ( iter != m_List.rend () )
            {
                *ppItem = *iter;
                return *iter;
            }
        }

        *ppItem = NULL;
        return NULL;
    }

    return NULL;
}


void CMenuPage::Update ( void )
{
    if ( m_pSelected )
    {
        m_pSelected->SetSelected ( true );

        int i = 0;
        list < CMenuItem* > ::iterator iter = m_List.begin ();
        for ( ; iter != m_List.end (); iter++ )
        {
            if ( *iter == m_pSelected )
            {
                m_iSelected = i;
                break;
            }

            i++;
        }

        if ( m_ucType != MENUPAGE_INPUT )
        {
            if ( m_iSelected - m_iScroll >= m_iRows )
            {
                m_iScroll = m_iSelected - m_iRows + 1;
            }
            else if ( m_iSelected - m_iScroll < 0 )
            {
                m_iScroll = m_iSelected;
            }
        }
    }
    else
    {
        m_iScroll = 0;
        m_iSelected = 0;
        if ( m_List.size () > 0 )
        {
            m_pSelected = *m_List.begin ();
        }
    }
}


CMenuPage::CMenuPage ( CClientManager* pManager, CMenu* pMenu, unsigned char ucType )
{
    m_pManager = pManager;
    m_pMenu = pMenu;
    m_ucType = ucType;
    m_szTitle = NULL;
    m_pSelected = NULL;
    m_iSelected = 0;
    m_bUnknown1C = true;
    m_bMoving = false;
    m_iCount = 0;
    m_bCanRemove = true;
    m_szString = NULL;
    m_pfnEscape = NULL;
    m_pfnInput = NULL;
    m_pfnSelect = NULL;
    m_pfnMove = NULL;
    m_pfnShow = NULL;
    m_iRows = 6;
    m_iScroll = 0;
    m_szDescription = NULL;
    memset ( m_szInput, 0, sizeof ( m_szInput ) );
    m_bInteger = false;
    m_bFloat = false;
    m_ulLastSearch = 0;
    memset ( m_szSearch, 0, sizeof ( m_szSearch ) );
}


void CMenuPage::SelectNext ( unsigned int uiCount )
{
    if ( m_ucType != MENUPAGE_INPUT )
    {
        if ( m_pSelected )
        {
            m_pSelected->SetSelected ( false );
        }

        CMenuItem* pStart = m_pSelected;
        for ( unsigned int i = 0; i < uiCount; i++ )
        {
            GetNext ( &m_pSelected );
            if ( !m_pSelected )
            {
                break;
            }
        }

        if ( !m_pSelected )
        {
            // Wrap around for single steps, stop at the end for pages
            if ( uiCount <= 1 )
            {
                m_pSelected = GetFirst ( &m_pSelected );
            }
            else
            {
                m_pSelected = GetLast ( &m_pSelected );
            }

            pStart = m_pSelected;
        }

        while ( m_pSelected && !m_pSelected->IsVisible () && m_pSelected != pStart )
        {
            GetNext ( &m_pSelected );
        }

        Update ();

        if ( m_pSelected && m_pfnSelect )
        {
            m_pfnSelect ( this, m_pSelected );
        }
    }
}


void CMenuPage::SelectPrevious ( unsigned int uiCount )
{
    if ( m_ucType != MENUPAGE_INPUT )
    {
        if ( m_pSelected )
        {
            m_pSelected->SetSelected ( false );
        }

        CMenuItem* pStart = m_pSelected;
        for ( unsigned int i = 0; i < uiCount; i++ )
        {
            GetPrevious ( &m_pSelected );
            if ( !m_pSelected )
            {
                break;
            }
        }

        if ( !m_pSelected )
        {
            // Wrap around for single steps, stop at the end for pages
            if ( uiCount <= 1 )
            {
                m_pSelected = GetLast ( &m_pSelected );
            }
            else
            {
                m_pSelected = GetFirst ( &m_pSelected );
            }

            pStart = m_pSelected;
        }

        while ( m_pSelected && !m_pSelected->IsVisible () && m_pSelected != pStart )
        {
            GetPrevious ( &m_pSelected );
        }

        Update ();

        if ( m_pfnSelect && m_pSelected )
        {
            m_pfnSelect ( this, m_pSelected );
        }
    }
}


void CMenuPage::MoveUp ( void )
{
    if ( m_pSelected && m_iSelected > 0 )
    {
        list < CMenuItem* > ::iterator iter = m_List.begin ();
        for ( ; iter != m_List.end (); iter++ )
        {
            if ( *iter == m_pSelected )
            {
                list < CMenuItem* > ::iterator iterOld = iter;
                iter--;

                CMenuItem* pOther = *iter;
                CMenuItem* pItem = *iterOld;
                *iter = pItem;
                *iterOld = pOther;

                Update ();

                if ( m_pfnMove )
                {
                    m_pfnMove ( this, pItem );
                }
            }
        }
    }
}


void CMenuPage::MoveDown ( void )
{
    if ( m_pSelected && m_iSelected < m_List.size () - 1 )
    {
        list < CMenuItem* > ::iterator iter = m_List.begin ();
        for ( ; iter != m_List.end (); iter++ )
        {
            if ( *iter == m_pSelected )
            {
                list < CMenuItem* > ::iterator iterOld = iter;
                iter++;

                CMenuItem* pOther = *iter;
                CMenuItem* pItem = *iterOld;
                *iter = pItem;
                *iterOld = pOther;

                Update ();

                if ( m_pfnMove )
                {
                    m_pfnMove ( this, pItem );
                }
            }
        }
    }
}


bool CMenuPage::ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam )
{
    switch ( uMsg )
    {
        case WM_KEYDOWN:
        {
            switch ( wParam )
            {
                case VK_DOWN:
                {
                    if ( m_ucType != MENUPAGE_LIST && m_bMoving )
                    {
                        if ( m_ucType == MENUPAGE_REORDER )
                        {
                            MoveDown ();
                            return true;
                        }
                    }
                    else
                    {
                        SelectNext ( 1 );
                        return true;
                    }

                    break;
                }

                case VK_UP:
                {
                    if ( m_ucType != MENUPAGE_LIST && m_bMoving )
                    {
                        if ( m_ucType == MENUPAGE_REORDER )
                        {
                            MoveUp ();
                            return true;
                        }
                    }
                    else
                    {
                        SelectPrevious ( 1 );
                        return true;
                    }

                    break;
                }

                case VK_NEXT:
                {
                    SelectNext ( m_iRows - 1 );
                    return true;
                }

                case VK_PRIOR:
                {
                    SelectPrevious ( m_iRows - 1 );
                    return true;
                }

                case VK_BACK:
                {
                    if ( strlen ( m_szInput ) > 0 )
                    {
                        m_szInput [ strlen ( m_szInput ) - 1 ] = 0;
                    }

                    return true;
                }

                case VK_RETURN:
                {
                    if ( m_ucType == MENUPAGE_INPUT )
                    {
                        if ( m_pfnInput )
                        {
                            m_pfnInput ( this );
                        }

                        return true;
                    }

                    if ( !m_bMoving )
                    {
                        if ( m_pSelected )
                        {
                            m_pSelected->Select ();
                        }

                        if ( m_ucType == MENUPAGE_REORDER )
                        {
                            m_bMoving = true;
                        }
                    }
                    else
                    {
                        m_bMoving = false;
                    }

                    break;
                }
            }

            break;
        }

        case WM_CHAR:
        {
            if ( m_ucType == MENUPAGE_INPUT )
            {
                if ( ( !m_bFloat && !m_bInteger && ( IsCharAlphaNumeric ( static_cast < TCHAR > ( wParam ) ) || wParam == ' ' || wParam == '.' || wParam == '-' ) ) ||
                     ( m_bInteger && wParam >= '0' && wParam <= '9' ) ||
                     ( m_bFloat && ( ( wParam >= '0' && wParam <= '9' ) || wParam == ' ' || wParam == '.' || wParam == '-' ) ) )
                {
                    if ( strlen ( m_szInput ) < 260 )
                    {
                        m_szInput [ strlen ( m_szInput ) + 1 ] = 0;
                        m_szInput [ strlen ( m_szInput ) ] = static_cast < char > ( wParam );
                    }
                }
            }
            else
            {
                if ( IsCharAlphaNumeric ( static_cast < TCHAR > ( wParam ) ) || wParam == ' ' || wParam == '.' )
                {
                    if ( strlen ( m_szSearch ) < 260 )
                    {
                        char szText [ 260 ] = "";

                        // Start over after a second without a key
                        if ( timeGetTime () - m_ulLastSearch > 1000 )
                        {
                            m_szSearch [ 0 ] = 0;
                        }

                        m_szSearch [ strlen ( m_szSearch ) + 1 ] = 0;
                        m_szSearch [ strlen ( m_szSearch ) ] = static_cast < char > ( wParam );
                        m_ulLastSearch = timeGetTime ();

                        list < CMenuItem* > ::iterator iter;
                        CMenuItem* pItem = First ( iter );
                        while ( pItem )
                        {
                            pItem->GetText ( szText, 260 );
                            if ( strstr ( strupr ( szText ), strupr ( m_szSearch ) ) )
                            {
                                m_pSelected->SetSelected ( false );
                                pItem->SetSelected ( true );
                                m_pSelected = pItem;
                                Update ();

                                if ( m_pfnSelect )
                                {
                                    m_pfnSelect ( this, m_pSelected );
                                }

                                return false;
                            }

                            pItem = Next ( iter );
                        }
                    }
                }
            }

            break;
        }
    }

    return false;
}


void CMenuPage::SelectIndex ( int iIndex )
{
    if ( iIndex < m_iCount )
    {
        if ( m_pSelected )
        {
            m_pSelected->SetSelected ( false );
        }

        m_pSelected = NULL;

        int i = 0;
        list < CMenuItem* > ::iterator iter = m_List.begin ();
        for ( ; iter != m_List.end (); iter++ )
        {
            if ( i == iIndex )
            {
                m_pSelected = *iter;
            }

            i++;
        }

        Update ();

        if ( m_pfnSelect && m_pSelected )
        {
            m_pfnSelect ( this, m_pSelected );
        }
    }
}


void CMenuPage::AddItem ( CMenuItem* pItem )
{
    if ( pItem )
    {
        if ( m_List.size () == 0 )
        {
            pItem->SetSelected ( true );
            m_pSelected = pItem;
        }

        m_List.push_back ( pItem );
        m_iCount++;
    }
}


CMenuItem* CMenuPage::GetSelected ( void )
{
    return m_pSelected;
}


int CMenuPage::GetSelectedIndex ( void )
{
    return m_iSelected;
}


void CMenuPage::SetMenu ( CMenu* pMenu )
{
    m_pMenu = pMenu;
}


CMenuItem* CMenuPage::GetFirst ( CMenuItem** ppItem )
{
    if ( ppItem )
    {
        if ( m_List.size () > 0 )
        {
            return *ppItem = *m_List.begin ();
        }

        *ppItem = NULL;
    }

    return NULL;
}


CMenuItem* CMenuPage::GetLast ( CMenuItem** ppItem )
{
    if ( ppItem )
    {
        if ( m_List.size () > 0 )
        {
            return *ppItem = m_List.back ();
        }

        *ppItem = NULL;
    }

    return NULL;
}
