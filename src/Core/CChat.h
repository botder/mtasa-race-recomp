/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CChat.h
*  PURPOSE:     Chat box
*
*****************************************************************************/

#ifndef __CCHAT_H
#define __CCHAT_H

#include <gui/CGUI.h>

#define CHAT_LINES              7
#define CHAT_LINE_LENGTH        96
#define CHAT_BUFFER             256

class CColor : public CGUIColor
{
public:
    CColor ( void )
    {
        R = 0;
        G = 0;
        B = 0;
    }

    CColor ( unsigned char _R, unsigned char _G, unsigned char _B )
    {
        R = _R;
        G = _G;
        B = _B;
    }
};

class CChatLine
{
public:
                            CChatLine               ( CGUI* pGUI, CGUIPosition Position, const char* szText, CColor Color );
    inline                  ~CChatLine              ( void )            { if ( m_pLabel ) delete m_pLabel; };

    void                    Animate                 ( CGUIPosition Position, float fAlpha, unsigned long ulTime );
    void                    DoPulse                 ( void );
    inline void             FinishAnimation         ( void );

    inline CGUILabel*       GetLabel                ( void )            { return m_pLabel; };
    inline void             SetVisible              ( bool bVisible )   { m_pLabel->SetVisible ( bVisible ); };

private:
    CGUILabel*              m_pLabel;               // +0x00
    char                    m_szText [ CHAT_LINE_LENGTH ];

    bool                    m_bAnimating;           // +0x64
    long                    m_lStartTime;
    long                    m_lEndTime;             // +0x6c
    float                   m_fStartAlpha;
    float                   m_fTargetAlpha;
    CGUIPosition            m_StartPosition;        // +0x78
    CGUIPosition            m_TargetPosition;       // +0x80
};

class CChat
{
public:
                            CChat                   ( CGUI* pGUI, float fX, float fY );
                            ~CChat                  ( void );

    void                    DoPulse                 ( void );

    void                    Output                  ( const char* szText, bool bKeepColor );
    void                    Clear                   ( void );

    void                    SetVisible              ( bool bVisible );

    void                    SetInputEnabled         ( bool bEnabled );
    bool                    IsInputEnabled          ( void );

    void                    SetTextColor            ( CColor Color );

private:
    void                    AddLine                 ( const char* szText );
    bool                    WordWrap                ( CGUIFont* pFont, const char* szInput, char* szOutput, float fWidth, size_t sizeOutput, int* piLines );

    bool                    CharacterKeyHandler     ( const CEGUI::EventArgs& Args );

    CGUI*                   m_pGUI;                 // +0x00
    CGUIStaticImage*        m_pBackground;
    CGUIStaticImage*        m_pInputBackground;     // +0x08
    CChatLine*              m_pLines [ CHAT_LINES ];
    CChatLine*              m_pFadingLine;          // +0x28
    CGUILabel*              m_pSayLabel;
    CGUILabel*              m_pInputLabel;          // +0x30
    char                    m_szInput [ 100 ];
    float                   m_fX;                   // +0x98
    float                   m_fY;
    CColor                  m_Color;                // +0xa0
    bool                    m_bInputEnabled;        // +0xa3
};

#endif
