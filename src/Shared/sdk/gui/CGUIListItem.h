/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUIListItem.h
*  PURPOSE:     Item of a grid list
*
*****************************************************************************/

#ifndef __CGUILISTITEM_H
#define __CGUILISTITEM_H

class CGUIStaticImage;

class CGUIListItem
{
public:
    enum Type
    {
        TextItem = 0,
        NumberItem,
        ImageItem
    };

                        CGUIListItem    ( const char* szText, unsigned int uiType = TextItem, CGUIStaticImage* pImage = NULL );
                        ~CGUIListItem   ( void );

    void                SetText         ( CEGUI::String Text );
    void                SetImage        ( CGUIStaticImage* pImage );

    CEGUI::ListboxItem* GetListItem     ( void );

private:
    unsigned int        m_uiType;
    CEGUI::ListboxItem* m_pListItem;
};

#endif
