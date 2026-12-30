/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CChat.cpp
*  PURPOSE:     Chat box
*
*****************************************************************************/

#include "StdInc.h"


bool CChat::IsInputEnabled ( void )
{
    return m_bInputEnabled;
}


void CChat::SetTextColor ( CColor Color )
{
    m_Color = Color;
}


bool CChat::WordWrap ( CGUIFont* pFont, const char* szInput, char* szOutput, float fWidth, size_t sizeOutput, int* piLines )
{
    float fLineWidth = 0;
    unsigned int uiPosition = 0;
    char szCharacter [2];

    if ( pFont && szInput && szOutput )
    {
        if ( piLines )
            *piLines = 1;

        while ( *szInput && uiPosition < sizeOutput - 5 )
        {
            char c = *( szInput++ );

            if ( c == '\n' )
            {
                szOutput [uiPosition++] = c;
                fLineWidth = 0;
                continue;
            }

            if ( c != ' ' )
            {
                szCharacter [0] = c;
                szCharacter [1] = 0;
                fLineWidth += pFont->GetTextExtent ( szCharacter );
            }

            if ( fLineWidth >= fWidth )
            {
                szOutput [uiPosition++] = '\n';
                if ( piLines )
                    ( *piLines )++;
                fLineWidth = 0;
                continue;
            }

            szOutput [uiPosition++] = c;

            // Does the next word still fit into this line?
            if ( c == ' ' )
            {
                const char* p = szInput;
                float fWordWidth = 0;
                while ( *p )
                {
                    c = *( p++ );

                    szCharacter [0] = c;
                    szCharacter [1] = 0;
                    fWordWidth += pFont->GetTextExtent ( szCharacter );

                    if ( fWordWidth + fLineWidth >= fWidth )
                    {
                        szOutput [uiPosition++] = '\n';
                        if ( piLines )
                            ( *piLines )++;
                        fLineWidth = 0;
                        break;
                    }

                    if ( c == ' ' || c == '\n' )
                    {
                        szOutput [uiPosition] = 0;
                        size_t sizeWord = p - szInput - 1;
                        strncat ( szOutput, szInput, sizeWord );
                        uiPosition += sizeWord;
                        szInput += sizeWord;

                        if ( c == ' ' )
                            fLineWidth += fWordWidth;
                        else
                            fLineWidth = 0;
                        break;
                    }
                }
            }
        }

        szOutput [uiPosition] = 0;
        return true;
    }

    return false;
}


void CChat::SetVisible ( bool bVisible )
{
    if ( bVisible )
    {
        m_pSayLabel->SetVisible ( m_bInputEnabled );
        m_pInputBackground->SetVisible ( m_bInputEnabled );
    }
    else
    {
        m_pSayLabel->SetVisible ( false );
        m_pInputBackground->SetVisible ( false );
    }

    m_pBackground->SetVisible ( bVisible );

    for ( int i = 0; i < CHAT_LINES; i++ )
    {
        if ( m_pLines [i] )
            m_pLines [i]->SetVisible ( bVisible );
    }
}


void CChat::SetInputEnabled ( bool bEnabled )
{
    CCore::GetSingleton ().GetMultiplayer ()->DisablePadHandler ( bEnabled );

    m_bInputEnabled = bEnabled;
    m_szInput [0] = 0;
    m_pInputLabel->SetText ( "" );

    if ( m_pBackground->IsVisible () )
    {
        m_pSayLabel->SetVisible ( bEnabled );
        m_pInputBackground->SetVisible ( bEnabled );
    }
}


void CChat::Clear ( void )
{
    for ( int i = 0; i < CHAT_LINES; i++ )
    {
        if ( m_pLines [i] )
        {
            delete m_pLines [i];
            m_pLines [i] = NULL;
        }
    }
}


bool CChat::CharacterKeyHandler ( const CEGUI::EventArgs& Args )
{
    int iLines = 0;
    char szWrapped [192] = { 0 };

    // If we can take input
    if ( m_bInputEnabled && CLocalGUI::GetSingleton ().GetVisibleWindows () == 0 )
    {
        CEGUI::String strUnused;

        // Cast it to a set of keyboard arguments
        const CEGUI::KeyEventArgs& KeyboardArgs = reinterpret_cast < const CEGUI::KeyEventArgs& > ( Args );
        switch ( KeyboardArgs.codepoint )
        {
            default:
            {
                // If we haven't exceeded the maximum number of characters per chat message, append the char to the message
                size_t sizeLength = strlen ( m_szInput );
                if ( sizeLength < CHAT_LINE_LENGTH )
                {
                    m_szInput [sizeLength] = static_cast < char > ( KeyboardArgs.codepoint );
                    m_szInput [sizeLength + 1] = 0;

                    CGUISize Size ( 0.85f, 0 );
                    Size = m_pBackground->RelativeToAbsolute ( Size );
                    WordWrap ( m_pGUI->GetDefaultFont (), m_szInput, szWrapped, Size.fWidth, sizeof ( szWrapped ), &iLines );
                    m_pInputBackground->SetSize ( 0.4f, iLines * 0.025f );
                    m_pInputLabel->SetText ( szWrapped );
                }
                break;
            }

            case 13:
            {
                // Send it
                CCommands::GetSingleton ().Execute ( "say", m_szInput );
                m_pInputBackground->SetSize ( 0.4f, 0.025f );

                // Stop the input
                CLocalGUI::GetSingleton ().SetVisibleWindows ( false );
                SetInputEnabled ( false );
                break;
            }

            case 8:
            {
                // Remove the last character
                size_t sizeLength = strlen ( m_szInput );
                if ( sizeLength > 0 )
                {
                    m_szInput [sizeLength - 1] = 0;

                    CGUISize Size ( 0.85f, 0 );
                    Size = m_pBackground->RelativeToAbsolute ( Size );
                    WordWrap ( m_pGUI->GetDefaultFont (), m_szInput, szWrapped, Size.fWidth, sizeof ( szWrapped ), &iLines );
                    m_pInputBackground->SetSize ( 0.4f, iLines * 0.025f );
                    m_pInputLabel->SetText ( szWrapped );
                }
                break;
            }
        }
    }

    return true;
}


CChatLine::CChatLine ( CGUI* pGUI, CGUIPosition Position, const char* szText, CColor Color )
{
    m_lStartTime = 0;
    m_StartPosition.fX = 0;
    m_StartPosition.fY = 0;
    m_lEndTime = 0;
    m_TargetPosition.fX = 0;
    m_TargetPosition.fY = 0;
    m_bAnimating = false;

    strcpy ( m_szText, szText );

    // Create the label. It fades in
    m_pLabel = pGUI->CreateLabel ( NULL, szText );
    m_pLabel->SetPosition ( Position.fX, Position.fY );
    m_pLabel->SetTextColor ( 128, 255, 128 );
    m_pLabel->SetAlpha ( 0 );
    m_pLabel->SetTextColor ( Color );
}


void CChatLine::FinishAnimation ( void )
{
    if ( m_bAnimating )
    {
        m_pLabel->SetPosition ( m_TargetPosition );
        m_pLabel->SetAlpha ( m_fTargetAlpha );
    }
}


void CChatLine::Animate ( CGUIPosition Position, float fAlpha, unsigned long ulTime )
{
    // Jump to the end of the current animation
    FinishAnimation ();

    // Remember where we start
    m_lStartTime = clock ();
    m_StartPosition = m_pLabel->GetPosition ();
    m_fStartAlpha = m_pLabel->GetAlpha ();

    // And where we want to go
    m_lEndTime = clock () + ulTime;
    m_TargetPosition = Position;
    m_fTargetAlpha = fAlpha;
    m_bAnimating = true;
}


void CChatLine::DoPulse ( void )
{
    if ( m_bAnimating )
    {
        CGUIPosition Position;
        float fAlpha;

        if ( clock () < m_lEndTime )
        {
            long lDuration = m_lEndTime - m_lStartTime;
            long lElapsed = clock () - m_lStartTime;
            CGUIPosition Delta ( m_TargetPosition.fX - m_StartPosition.fX, m_TargetPosition.fY - m_StartPosition.fY );
            float fFactor = 1.0f / lDuration;
            float fElapsed = static_cast < float > ( lElapsed );

            Position.fX = Delta.fX * fFactor * fElapsed + m_StartPosition.fX;
            Position.fY = Delta.fY * fFactor * fElapsed + m_StartPosition.fY;
            fAlpha = ( m_fTargetAlpha - m_fStartAlpha ) * fFactor * fElapsed + m_fStartAlpha;
        }
        else
        {
            fAlpha = m_fTargetAlpha;
            Position = m_TargetPosition;
            m_bAnimating = false;
        }

        m_pLabel->SetPosition ( Position );
        m_pLabel->SetAlpha ( fAlpha );
    }
}


CChat::CChat ( CGUI* pGUI, float fX, float fY )
{
    m_pGUI = pGUI;
    m_fY = fY;
    m_bInputEnabled = false;
    m_pFadingLine = NULL;
    m_szInput [0] = 0;
    m_Color.R = 235;
    m_Color.G = 221;
    m_Color.B = 178;
    m_fX = fX;
    for ( int i = 0; i < CHAT_LINES; i++ )
        m_pLines [i] = NULL;

    // Create the background image
    m_pBackground = m_pGUI->CreateStaticImage ();
    m_pBackground->LoadFromFile ( "datafiles\\imagesets\\chat.png" );
    m_pBackground->MoveToBack ();
    m_pBackground->SetAlpha ( 0.4f );
    m_pBackground->SetEnabled ( false );
    m_pBackground->SetFrameEnabled ( false );
    m_pBackground->SetPosition ( fX, fY );
    m_pBackground->SetSize ( 0.4f, 0.16f );
    m_pBackground->SetZOrderingEnabled ( false );

    // Create the background image of the input
    m_pInputBackground = m_pGUI->CreateStaticImage ();
    m_pInputBackground->LoadFromFile ( "datafiles\\imagesets\\chatinput.png" );
    m_pInputBackground->MoveToBack ();
    m_pInputBackground->SetAlpha ( 0.4f );
    m_pInputBackground->SetEnabled ( false );
    m_pInputBackground->SetFrameEnabled ( false );
    m_pInputBackground->SetPosition ( fX, fY + 0.16f );
    m_pInputBackground->SetSize ( 0.4f, 0.025f );
    m_pInputBackground->SetZOrderingEnabled ( false );

    // Create the labels of the input
    m_pSayLabel = m_pGUI->CreateLabel ( NULL, "Say:" );
    m_pSayLabel->SetTextColor ( 172, 213, 254 );
    m_pSayLabel->SetPosition ( m_fX + 0.005f, m_fY + 0.155f );
    m_pSayLabel->SetVisible ( false );
    m_pSayLabel->SetMaximumSize ( 1.0f, 1.0f );
    m_pSayLabel->SetMinimumSize ( 1.0f, 1.0f );

    m_pInputLabel = m_pGUI->CreateLabel ();
    m_pInputLabel->SetTextColor ( 172, 213, 254 );
    m_pInputLabel->SetPosition ( m_fX + 0.041f, m_fY + 0.155f );
    m_pInputLabel->SetMaximumSize ( 1.0f, 1.0f );
    m_pInputLabel->SetMinimumSize ( 1.0f, 1.0f );

    m_pGUI->SetCharacterKeyHandler ( GUI_CALLBACK ( &CChat::CharacterKeyHandler, this ) );
}


CChat::~CChat ( void )
{
    if ( m_pInputLabel )
        delete m_pInputLabel;
    if ( m_pSayLabel )
        delete m_pSayLabel;
    if ( m_pBackground )
        delete m_pBackground;
    if ( m_pInputBackground )
        delete m_pInputBackground;

    for ( int i = 0; i < CHAT_LINES; i++ )
    {
        if ( m_pLines [i] )
            delete m_pLines [i];
    }
}


void CChat::DoPulse ( void )
{
    for ( int i = 0; i < CHAT_LINES; i++ )
    {
        if ( m_pLines [i] )
            m_pLines [i]->DoPulse ();
    }

    if ( m_pFadingLine )
        m_pFadingLine->DoPulse ();
}


void CChat::AddLine ( const char* szText )
{
    // Fade out the topmost line
    if ( m_pLines [CHAT_LINES - 1] )
    {
        if ( m_pFadingLine )
        {
            m_pFadingLine->FinishAnimation ();
            delete m_pFadingLine;
        }

        m_pFadingLine = m_pLines [CHAT_LINES - 1];
        m_pLines [CHAT_LINES - 1] = NULL;

        m_pFadingLine->FinishAnimation ();
        CGUIPosition Position = m_pFadingLine->GetLabel ()->GetPosition ();
        Position.fY -= 0.02f;
        m_pFadingLine->Animate ( Position, 0, 400 );
    }

    // Move up the other lines
    for ( int i = 0; i < CHAT_LINES; i++ )
    {
        if ( m_pLines [i] )
        {
            m_pLines [i]->FinishAnimation ();
            CGUIPosition Position = m_pLines [i]->GetLabel ()->GetPosition ();
            Position.fY -= 0.02f;
            m_pLines [i]->Animate ( Position, 1.0f, 400 );
        }
    }

    for ( int i = CHAT_LINES - 1; i > 0; i-- )
    {
        m_pLines [i] = m_pLines [i - 1];
    }

    // Wrap the text
    char szWrapped [CHAT_BUFFER];
    CGUISize Size ( 0.94f, 0 );
    Size = m_pBackground->RelativeToAbsolute ( Size );
    WordWrap ( m_pGUI->GetDefaultFont (), szText, szWrapped, Size.fWidth, CHAT_BUFFER - 1, NULL );

    // Only the first line of it
    char szLine [CHAT_BUFFER];
    memset ( szLine, 0, CHAT_BUFFER - 1 );
    const char* szNextLine = strchr ( szWrapped, '\n' );
    if ( szNextLine )
        strncpy ( szLine, szWrapped, szNextLine - szWrapped );
    else
        strncpy ( szLine, szWrapped, CHAT_BUFFER - 1 );

    // Add it at the bottom
    m_pLines [0] = new CChatLine ( m_pGUI, CGUIPosition ( m_fX + 0.005f, m_fY + 0.14f - 0.013f ), szLine, m_Color );
    m_pLines [0]->SetVisible ( m_pBackground->IsVisible () );
    m_pLines [0]->GetLabel ()->SetMaximumSize ( 1.0f, 1.0f );
    m_pLines [0]->GetLabel ()->SetMinimumSize ( 1.0f, 1.0f );
    m_pLines [0]->Animate ( CGUIPosition ( m_fX + 0.005f, m_fY + 0.14f - 0.013f ), 1.0f, 500 );

    // Then the next lines
    if ( szNextLine )
        AddLine ( szNextLine + 1 );
}


void CChat::Output ( const char* szText, bool bKeepColor )
{
    if ( !bKeepColor )
    {
        // Pick the color by the first character
        if ( szText [0] == '*' )
            m_Color = CColor ( 255, 100, 100 );
        else if ( szText [0] == '<' )
            m_Color = CColor ( 255, 168, 0 );
        else
            m_Color = CColor ( 235, 221, 178 );
    }

    AddLine ( szText );
}
