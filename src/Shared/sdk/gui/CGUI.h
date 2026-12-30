/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUI.h
*  PURPOSE:     Manager of the GUI
*
*****************************************************************************/

#ifndef __CGUI_H
#define __CGUI_H

#include "CGUITypes.h"
#include "CGUIElement.h"
#include "CGUIButton.h"
#include "CGUIEdit.h"
#include "CGUIFont.h"
#include "CGUIGridList.h"
#include "CGUILabel.h"
#include "CGUIListItem.h"
#include "CGUIMemo.h"
#include "CGUIMessageBox.h"
#include "CGUIPool.h"
#include "CGUIStaticImage.h"
#include "CGUITab.h"
#include "CGUITabPanel.h"
#include "CGUITexture.h"
#include "CGUIWindow.h"

class CGUI
{
public:
                        CGUI                    ( IDirect3DDevice9* pDevice );
                        ~CGUI                   ( void );

    void                Draw                    ( void );
    void                Invalidate              ( void );
    void                Restore                 ( void );

    void                ProcessMouseInput       ( CGUIMouseInput eMouseInput, unsigned long ulX = 0, unsigned long ulY = 0, CEGUI::MouseButton eMouseButton = CEGUI::NoButton );
    void                ProcessKeyboardInput    ( unsigned long ulKey, bool bIsDown );
    void                ProcessCharacter        ( unsigned long ulCharacter );

    CGUIFont*           GetDefaultFont          ( void );
    void                SetCursorEnabled        ( bool bEnabled );

    CGUIButton*         CreateButton            ( CGUIElement* pParent = NULL, const char* szCaption = "" );
    CGUIEdit*           CreateEdit              ( CGUIElement* pParent = NULL, const char* szText = "" );
    CGUIGridList*       CreateGridList          ( CGUIElement* pParent = NULL );
    CGUILabel*          CreateLabel             ( CGUIElement* pParent = NULL, const char* szText = "" );
    CGUIMemo*           CreateMemo              ( CGUIElement* pParent = NULL, const char* szText = "" );
    CGUIStaticImage*    CreateStaticImage       ( CGUIElement* pParent = NULL );
    CGUIWindow*         CreateWnd               ( CGUIElement* pParent = NULL, const char* szCaption = "" );
    CGUITabPanel*       CreateTabPanel          ( CGUIElement* pParent = NULL );
    CGUIFont*           CreateFnt               ( const char* szFontFile, unsigned int uiSize = 8, unsigned int uiFlags = 0 );
    CGUITexture*        CreateTexture           ( void );

    void                AddChild                ( CGUIElement* pChild );
    void                GetUniqueName           ( char* pBuf );

    void                SetCharacterKeyHandler  ( GUI_CALLBACK Callback );

    IDirect3DDevice9*           GetDevice           ( void );
    CEGUI::FontManager*         GetFontManager      ( void );
    CEGUI::ImagesetManager*     GetImagesetManager  ( void );
    CEGUI::DirectX9Renderer*    GetRenderer         ( void );
    CEGUI::WindowManager*       GetWindowManager    ( void );

private:
    void                Init                    ( void );

    int                         m_iUnknown;         // +0x00, set to 2
    CEGUI::FontManager*         m_pFontManager;
    CEGUI::ImagesetManager*     m_pImagesetManager; // +0x08
    CEGUI::DirectX9Renderer*    m_pRenderer;
    CEGUI::SchemeManager*       m_pSchemeManager;   // +0x10
    CEGUI::System*              m_pSystem;
    CEGUI::WindowManager*       m_pWindowManager;   // +0x18
    CEGUI::Window*              m_pTop;
    CGUIFont*                   m_pDefaultFont;     // +0x20
    CGUIFont*                   m_pFont;
    const CEGUI::Image*         m_pCursor;          // +0x28
    unsigned long               m_ulPreviousUnique;
    IDirect3DDevice9*           m_pDevice;          // +0x30
};

#endif
