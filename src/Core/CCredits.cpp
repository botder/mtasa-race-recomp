/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CCredits.cpp
*  PURPOSE:     The window with the credits
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

CCredits::CCredits ( CGUI* pManager, CMainMenu* pMainMenu )
{
    m_pManager = pManager;
    m_pMainMenu = pMainMenu;

    // Create our window
    m_pWindow = pManager->CreateWnd ( NULL, "About Multi Theft Auto 1.1.2" );
    m_pWindow->SetCloseButtonEnabled ( false );
    m_pWindow->SetMovable ( false );
    m_pWindow->SetPosition ( 0.15f, 0.25f );
    m_pWindow->SetSize ( 0.7f, 0.5f );
    m_pWindow->SetSizingEnabled ( false );
    m_pWindow->SetVisible ( false );

    // Create the credits labels
    m_pLabels [0] = pManager->CreateLabel ( m_pWindow,
                                            "== The Multi Theft Auto Development Team ==\n" \
                                            "Anne-Jan \"AJH\" Hak\n" \
                                            "Bloody\n" \
                                            "Cecill \"IJs\" Etheredge\n" \
                                            "Chris \"Cray\" McArthur\n" \
                                            "Christian \"ChrML\" Lundheim\n" \
                                            "Derek \"Slush\" Abdine\n" \
                                            "Ed \"eAi\" Lyons\n" \
                                            "Hans \"Blokker\" Roes\n" \
                                            "Kent \"Kent747\" Simon\n" \
                                            "Oliver \"Oli\" Brown\n" \
                                            "Chris \"RISO\" Hancock\n" \
                                            "Pieter \"trx\" Platenga" );
    m_pLabels [0]->SetPosition ( 0.022f, 1.0f );
    m_pLabels [0]->SetSize ( 0.95f, 6.0f );
    m_pLabels [0]->SetHorizontalAlign ( CGUI_ALIGN_HORIZONTALCENTER );

    m_pLabels [1] = pManager->CreateLabel ( m_pWindow,
                                            "== The Multi Theft Auto Quality Assurance Team Leaders ==\n" \
                                            "rebel\n" \
                                            "Ransom\n" \
                                            "JHXP\n" \
                                            "\n" \
                                            "== The Multi Theft Auto Quality Assurance Team ==\n" \
                                            "Aeron\n" \
                                            "Black Dragon\n" \
                                            "Blue Zircon\n" \
                                            "Boss\n" \
                                            "Brophy\n" \
                                            "DominionSpy\n" \
                                            "Dross\n" \
                                            "erorr404\n" \
                                            "FMJMACK\n" \
                                            "Gamefreek\n" \
                                            "HAZJ\n" \
                                            "Iggy\n" \
                                            "JonChappell\n" \
                                            "Joriz\n" \
                                            "MAD_BOY\n" \
                                            "Marcel\n" \
                                            "nick\n" \
                                            "Outback\n" \
                                            "Prontera\n" \
                                            "Samppa\n" \
                                            "Samurai_Ohk\n" \
                                            "slothman\n" \
                                            "So'lide\n" \
                                            "Talidan\n" \
                                            "theboas\n" \
                                            "Vandalite\n" \
                                            "xerox" );
    m_pLabels [1]->SetPosition ( 0.022f, 1.0f );
    m_pLabels [1]->SetSize ( 0.95f, 6.0f );
    m_pLabels [1]->SetHorizontalAlign ( CGUI_ALIGN_HORIZONTALCENTER );

    m_pLabels [2] = pManager->CreateLabel ( m_pWindow,
                                            "== Public Relations ==\n" \
                                            "JonChappell\n" \
                                            "xerox\n" \
                                            "\n" \
                                            "== The Multi Theft Auto Website Development Team ==\n" \
                                            "Harry (Lead)\n" \
                                            "DominionSpy\n" \
                                            "Xertoz\n" \
                                            "\n" \
                                            "== Special Thanks ==\n" \
                                            "Alexandru \"Rzialix\" Panait\n" \
                                            "Bill \"Sintax\" Blaiklock\n" \
                                            "Headfonez\n" \
                                            "kktos\n" \
                                            "kyeman\n" \
                                            "MrBump\n" \
                                            "ohsix\n" \
                                            "spec\n" \
                                            "xerox\n" \
                                            "Wojjie" );
    m_pLabels [2]->SetPosition ( 0.022f, 1.0f );
    m_pLabels [2]->SetSize ( 0.95f, 6.0f );
    m_pLabels [2]->SetHorizontalAlign ( CGUI_ALIGN_HORIZONTALCENTER );

    // Create the OK button
    m_pButtonOK = pManager->CreateButton ( m_pWindow, "OK" );
    m_pButtonOK->SetPosition ( 0.77f, 0.9f );
    m_pButtonOK->SetSize ( 0.2f, 0.07f );
    m_pButtonOK->SetVisible ( true );

    // Set up the events
    m_pButtonOK->SetClickHandler ( GUI_CALLBACK ( &CCredits::OnOKButtonClick, this ) );
}


CCredits::~CCredits ( void )
{
    // Delete the controls
    if ( m_pLabels [0] )
        delete m_pLabels [0];
    if ( m_pLabels [1] )
        delete m_pLabels [1];
    if ( m_pLabels [2] )
        delete m_pLabels [2];
    if ( m_pButtonOK )
        delete m_pButtonOK;
    if ( m_pWindow )
        delete m_pWindow;
}


void CCredits::Update ( void )
{
    if ( m_pWindow->IsVisible () )
    {
        // Scroll faster while control is held down
        if ( GetAsyncKeyState ( VK_CONTROL ) )
            m_lStartTime -= 50;

        // Start again at the end
        float fPosition = 1.0f - ( clock () - m_lStartTime ) * 0.0001f;
        if ( fPosition <= -3.2f )
            m_lStartTime = clock ();

        m_pLabels [0]->SetPosition ( 0.022f, fPosition );
        m_pLabels [1]->SetPosition ( 0.022f, fPosition + 0.59f );
        m_pLabels [2]->SetPosition ( 0.022f, fPosition + 2.07f );
    }
}


void CCredits::SetVisible ( bool bVisible )
{
    m_pWindow->SetVisible ( bVisible );

    // Store the start time so we begin rolling from the start
    m_lStartTime = clock ();
}


bool CCredits::OnOKButtonClick ( const CEGUI::EventArgs& Args )
{
    // Close
    m_pWindow->SetVisible ( false );
    m_pMainMenu->SetSubmenuOpen ( false );
    return true;
}
