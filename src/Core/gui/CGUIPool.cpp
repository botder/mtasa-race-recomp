/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        gui/CGUIPool.cpp
*  PURPOSE:     Pairs of list items and their CEGUI items
*
*****************************************************************************/

#include "StdInc.h"


CGUIListItem* CGUIPool::Find ( CEGUI::ListboxItem* pListItem )
{
    if ( m_ppEntries )
    {
        for ( int i = 0; i < m_iSize; i++ )
        {
            if ( m_ppEntries [ i ] && m_ppEntries [ i ]->pListItem == pListItem )
                return m_ppEntries [ i ]->pItem;
        }
    }

    return NULL;
}


void CGUIPool::Delete ( int iFirst, int iCount )
{
    if ( m_ppEntries )
    {
        for ( int i = iFirst; i < iFirst + iCount; i++ )
        {
            SGUIPoolEntry* pEntry = m_ppEntries [ i ];
            if ( pEntry )
            {
                if ( m_bDeleteItems && pEntry->pItem )
                    delete pEntry->pItem;

                if ( m_bDeleteListItems && pEntry->pListItem )
                    delete pEntry->pListItem;

                delete pEntry;
                m_ppEntries [ i ] = NULL;
            }
        }
    }
}


void CGUIPool::SetSize ( int iSize )
{
    // Delete the entries that do not fit anymore
    if ( iSize < m_iSize )
        Delete ( iSize, m_iSize - iSize );

    SGUIPoolEntry** ppOld = m_ppEntries;
    if ( ppOld )
    {
        m_ppEntries = new SGUIPoolEntry* [ iSize ];
        memcpy ( m_ppEntries, ppOld, m_iSize * sizeof ( SGUIPoolEntry* ) );
        delete [] ppOld;
    }
    else
    {
        m_ppEntries = new SGUIPoolEntry* [ iSize ];
    }

    // Clear the new entries
    if ( iSize > m_iSize )
    {
        if ( m_iSize > 0 )
        {
            for ( int i = m_iSize - 1; i < iSize; i++ )
                m_ppEntries [ i ] = NULL;
        }
        else
        {
            for ( int i = 0; i < iSize; i++ )
                m_ppEntries [ i ] = NULL;
        }
    }

    m_iSize = iSize;
    if ( m_iFree >= iSize )
        m_iFree = 0;
}


CGUIPool::CGUIPool ( int iSize, bool bDeleteItems, bool bDeleteListItems )
{
    m_ppEntries = NULL;
    m_iSize = 0;
    m_iFree = 0;
    m_bDeleteItems = bDeleteItems;
    m_bDeleteListItems = bDeleteListItems;

    if ( iSize )
        SetSize ( iSize );
}


void CGUIPool::Clear ( void )
{
    Delete ( 0, m_iSize );
}


int CGUIPool::FindFree ( void )
{
    while ( true )
    {
        if ( m_ppEntries )
        {
            for ( int i = m_iFree; i < m_iSize; i++ )
            {
                if ( !m_ppEntries [ i ] )
                {
                    m_iFree = i;
                    return i;
                }
            }
        }

        // No free entry left, so make room for more
        m_iFree = m_iSize - 1;
        SetSize ( m_iSize + 50 );
    }
}


CGUIPool::~CGUIPool ( void )
{
    Delete ( 0, m_iSize );

    if ( m_ppEntries )
        delete [] m_ppEntries;
}


void CGUIPool::Add ( CGUIListItem* pItem, CEGUI::ListboxItem* pListItem )
{
    SGUIPoolEntry* pEntry = new SGUIPoolEntry;
    pEntry->pItem = pItem;
    pEntry->pListItem = pListItem;

    m_ppEntries [ FindFree () ] = pEntry;
}
