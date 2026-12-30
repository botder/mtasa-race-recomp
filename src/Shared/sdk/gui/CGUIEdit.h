/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUIEdit.h
*  PURPOSE:     Edit box
*
*****************************************************************************/

#ifndef __CGUIEDIT_H
#define __CGUIEDIT_H

#include "CGUIElement.h"

class CGUIEdit : public CGUIElement
{
public:
                    CGUIEdit                ( CGUI* pGUI, CGUIElement* pParent, const char* szText );
                    ~CGUIEdit               ( void );

    void            SetMasked               ( bool bMasked );
    void            SetMaxLength            ( unsigned int uiMaxLength );
    void            SetCaratAtEnd           ( void );

    void            SetTextAcceptedHandler  ( GUI_CALLBACK Callback );
};

#endif
