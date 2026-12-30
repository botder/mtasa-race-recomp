/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUIMemo.h
*  PURPOSE:     Multi-line edit box
*
*****************************************************************************/

#ifndef __CGUIMEMO_H
#define __CGUIMEMO_H

#include "CGUIElement.h"

class CGUIMemo : public CGUIElement
{
public:
                    CGUIMemo                ( CGUI* pGUI, CGUIElement* pParent, const char* szText );
                    ~CGUIMemo               ( void );

    void            SetReadOnly             ( bool bReadOnly );
    void            SetCaratAtEnd           ( void );

    void            SetTextChangedHandler   ( GUI_CALLBACK Callback );
};

#endif
