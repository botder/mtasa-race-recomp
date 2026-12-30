/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        gui/CGUIMain.cpp
*  PURPOSE:     Manager of the GUI
*
*****************************************************************************/

#include "StdInc.h"
#include "MtaPath.h"


void CGUI::Draw ( void )
{
    if ( m_pSystem )
        m_pSystem->renderGUI ();
}


void CGUI::Invalidate ( void )
{
    m_pRenderer->preD3DReset ();
}


void CGUI::Restore ( void )
{
    m_pRenderer->postD3DReset ();
}


void CGUI::ProcessMouseInput ( CGUIMouseInput eMouseInput, unsigned long ulX, unsigned long ulY, CEGUI::MouseButton eMouseButton )
{
    switch ( eMouseInput )
    {
        case CGUI_MI_MOUSEMOVE:
            m_pSystem->injectMouseMove ( static_cast < float > ( ulX ), static_cast < float > ( ulY ) );
            break;
        case CGUI_MI_MOUSEPOS:
            m_pSystem->injectMousePosition ( static_cast < float > ( ulX ), static_cast < float > ( ulY ) );
            break;
        case CGUI_MI_MOUSEDOWN:
            m_pSystem->injectMouseButtonDown ( eMouseButton );
            break;
        case CGUI_MI_MOUSEUP:
            m_pSystem->injectMouseButtonUp ( eMouseButton );
            break;
        case CGUI_MI_MOUSEWHEEL:
        {
            float fWheel = static_cast < float > ( ulX );
            if ( fWheel > 0.0f )
                m_pSystem->injectMouseWheelChange ( 1.0f );
            else
                m_pSystem->injectMouseWheelChange ( -1.0f );
            break;
        }
    }
}


void CGUI::ProcessKeyboardInput ( unsigned long ulKey, bool bIsDown )
{
    if ( bIsDown )
        m_pSystem->injectKeyDown ( ulKey );
    else
        m_pSystem->injectKeyUp ( ulKey );
}


void CGUI::ProcessCharacter ( unsigned long ulCharacter )
{
    m_pSystem->injectChar ( ulCharacter );
}


CGUIFont* CGUI::GetDefaultFont ( void )
{
    return m_pDefaultFont;
}


void CGUI::SetCursorEnabled ( bool bEnabled )
{
    if ( bEnabled )
        CEGUI::MouseCursor::getSingleton ().show ();
    else
        CEGUI::MouseCursor::getSingleton ().hide ();
}


CGUIButton* CGUI::CreateButton ( CGUIElement* pParent, const char* szCaption )
{
    return new CGUIButton ( this, pParent, szCaption );
}


CGUIEdit* CGUI::CreateEdit ( CGUIElement* pParent, const char* szText )
{
    return new CGUIEdit ( this, pParent, szText );
}


CGUIGridList* CGUI::CreateGridList ( CGUIElement* pParent )
{
    return new CGUIGridList ( this, pParent );
}


CGUILabel* CGUI::CreateLabel ( CGUIElement* pParent, const char* szText )
{
    return new CGUILabel ( this, pParent, szText );
}


CGUIMemo* CGUI::CreateMemo ( CGUIElement* pParent, const char* szText )
{
    return new CGUIMemo ( this, pParent, szText );
}


CGUIStaticImage* CGUI::CreateStaticImage ( CGUIElement* pParent )
{
    return new CGUIStaticImage ( this, pParent );
}


CGUIWindow* CGUI::CreateWnd ( CGUIElement* pParent, const char* szCaption )
{
    return new CGUIWindow ( this, pParent, szCaption );
}


CGUITabPanel* CGUI::CreateTabPanel ( CGUIElement* pParent )
{
    return new CGUITabPanel ( this, pParent );
}


CGUIFont* CGUI::CreateFnt ( const char* szFontFile, unsigned int uiSize, unsigned int uiFlags )
{
    return new CGUIFont ( this, szFontFile, uiSize, uiFlags );
}


CGUITexture* CGUI::CreateTexture ( void )
{
    return new CGUITexture ( this );
}


void CGUI::AddChild ( CGUIElement* pChild )
{
    m_pTop->addChildWindow ( pChild->m_pWindow );
}


void CGUI::GetUniqueName ( char* pBuf )
{
    // The bytes of the counter are the name
    *reinterpret_cast < unsigned long* > ( pBuf ) = m_ulPreviousUnique++;
    pBuf [ sizeof ( unsigned long ) ] = 0;
}


IDirect3DDevice9* CGUI::GetDevice ( void )
{
    return m_pDevice;
}


void CGUI::Init ( void )
{
    // Get pointers to various stuff from CEGUI singletons
    m_pFontManager = CEGUI::FontManager::getSingletonPtr ();
    m_pImagesetManager = CEGUI::ImagesetManager::getSingletonPtr ();
    m_pSchemeManager = CEGUI::SchemeManager::getSingletonPtr ();
    m_pWindowManager = CEGUI::WindowManager::getSingletonPtr ();

    // Load our font
    m_pFont = CreateFnt ( GetMtaPath ( "datafiles\\fonts\\verdana.ttf" ).c_str (), 8 );
    m_pFont->SetNativeResolution ( 800, 600 );
    m_pDefaultFont = m_pFont;

    // Create dummy GUI root
    m_pTop = m_pWindowManager->createWindow ( "DefaultWindow", "guiroot" );
    m_pSystem->setGUISheet ( m_pTop );

    // Set our default font
    m_pSystem->setDefaultFont ( m_pDefaultFont->GetFont () );

    // Grab our default cursor
    m_pCursor = m_pSystem->getDefaultMouseCursor ();

    // Used to create unique names for widget instances
    m_ulPreviousUnique = 1;
}


CGUI::CGUI ( IDirect3DDevice9* pDevice )
{
    m_pDevice = pDevice;
    m_iUnknown = 2;

    // Create the renderer and the GUI system
    m_pRenderer = new CEGUI::DirectX9Renderer ( pDevice, 0 );
    m_pSystem = new CEGUI::System ( m_pRenderer );

    Init ();
}


CGUI::~CGUI ( void )
{
}


void CGUI::SetCharacterKeyHandler ( GUI_CALLBACK Callback )
{
    CEGUI::GlobalEventSet::getSingleton ().subscribeEvent ( "Window/CharacterKey", Callback );
}


CEGUI::FontManager* CGUI::GetFontManager ( void )
{
    return m_pFontManager;
}


CEGUI::ImagesetManager* CGUI::GetImagesetManager ( void )
{
    return m_pImagesetManager;
}


CEGUI::DirectX9Renderer* CGUI::GetRenderer ( void )
{
    return m_pRenderer;
}


CEGUI::WindowManager* CGUI::GetWindowManager ( void )
{
    return m_pWindowManager;
}
