/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUITab.h
*  PURPOSE:     Page of a tab panel
*
*****************************************************************************/

#ifndef __CGUITAB_H
#define __CGUITAB_H

#include "CGUIElement.h"

class CGUITab : public CGUIElement
{
public:
                    CGUITab                 ( CGUI* pGUI, CGUIElement* pParent, const char* szCaption );
                    ~CGUITab                ( void );
};

#endif
