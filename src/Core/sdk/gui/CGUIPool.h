/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUIPool.h
*  PURPOSE:     Pairs of list items and their CEGUI items
*
*****************************************************************************/

#ifndef __CGUIPOOL_H
#define __CGUIPOOL_H

class CGUIListItem;

struct SGUIPoolEntry
{
    CGUIListItem*       pItem;
    CEGUI::ListboxItem* pListItem;
};

class CGUIPool
{
public:
                    CGUIPool        ( int iSize, bool bDeleteItems, bool bDeleteListItems );
                    ~CGUIPool       ( void );

    void            Add             ( CGUIListItem* pItem, CEGUI::ListboxItem* pListItem );
    CGUIListItem*   Find            ( CEGUI::ListboxItem* pListItem );
    void            Clear           ( void );

private:
    void            SetSize         ( int iSize );
    void            Delete          ( int iFirst, int iCount );
    int             FindFree        ( void );

    SGUIPoolEntry** m_ppEntries;
    int             m_iSize;
    int             m_iFree;
    bool            m_bDeleteItems;
    bool            m_bDeleteListItems;
};

#endif
