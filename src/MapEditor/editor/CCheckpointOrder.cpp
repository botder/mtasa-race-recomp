#include "StdInc.h"

CCheckpointOrder* g_pCheckpointOrder = NULL;


CCheckpointOrder::~CCheckpointOrder ( void )
{
    m_pPage->DeleteAll ();
    delete m_pPage;
    g_pCheckpointOrder = NULL;
}


void CCheckpointOrder::Show ( void )
{
    m_pPage->DeleteAll ();

    CEditorCheckpoint* pCheckpoint = m_pData->GetFirstCheckpoint ();
    if ( pCheckpoint )
    {
        while ( pCheckpoint )
        {
            char szName [ 64 ];
            CMenuItem* pItem = m_pPage->AddItem ( static_cast < MenuItemCallback > ( NULL ) );
            pItem->SetData ( pCheckpoint );
            pItem->SetText ( pCheckpoint->GetName ( szName, 64 ) );
            pCheckpoint = pCheckpoint->GetNext ();
        }

        m_pMenu->SetPage ( m_pPage );
        m_pPage->SetEscapeCallback ( Callback_Escape );
        g_pEditor->GetRaceEditor ()->GetElementEdit ()->Deselect ( false );
        g_pEditor->GetMessageBox ()->Show ( "Select the checkpoint you wish to move using the enter key, then use arrow keys to move up and down the list. Press enter when done.", 0, 0xAA80FFFF, 0xFF000000, 0.035f );
        m_bActive = true;
    }
    else
    {
        g_pEditor->GetMessageBox ()->Show ( "No checkpoints to order!", 5000, 0xFF0080FF, 0xFF000000, 0.035f );
        m_bActive = false;
    }
}


void CCheckpointOrder::Refresh ( void )
{
    if ( m_bActive )
    {
        Show ();
        m_pMenu->Back ();
    }
}


void CCheckpointOrder::Callback_Move ( CMenuPage* pPage, CMenuItem* pItem )
{
    if ( pPage )
    {
        // The last checkpoint has a type of its own
        CEditorCheckpoint* pLast = g_pCheckpointOrder->m_pData->GetLastCheckpoint ();
        if ( pLast->GetCheckpointType () == CClientCheckpoint::TYPE_NONE )
        {
            pLast->SetCheckpointType ( CClientCheckpoint::TYPE_NORMAL );
        }

        g_pCheckpointOrder->m_pData->SetFirstCheckpoint ( NULL );

        CEditorCheckpoint* pPrevious = NULL;
        list < CMenuItem* > ::iterator iter;
        CMenuItem* pCurrent = pPage->First ( iter );
        while ( pCurrent )
        {
            CEditorCheckpoint* pCheckpoint = reinterpret_cast < CEditorCheckpoint* > ( pCurrent->GetData () );
            if ( pCheckpoint )
            {
                pCheckpoint->SetNext ( NULL );
                if ( pPrevious )
                {
                    pPrevious->SetNext ( pCheckpoint );
                }
                else
                {
                    g_pCheckpointOrder->m_pData->SetFirstCheckpoint ( pCheckpoint );
                }

                pPrevious = pCheckpoint;
            }

            pCurrent = pPage->Next ( iter );
        }

        pLast = g_pCheckpointOrder->m_pData->GetLastCheckpoint ();
        if ( pLast && pLast->GetCheckpointType () == CClientCheckpoint::TYPE_NORMAL )
        {
            pLast->SetNext ( NULL );
            pLast->SetCheckpointType ( CClientCheckpoint::TYPE_NONE );
        }
    }
}


CCheckpointOrder::CCheckpointOrder ( CClientManager* pManager, CMenu* pMenu, CEditorData* pData )
{
    g_pCheckpointOrder = this;

    m_pManager = pManager;
    m_pMenu = pMenu;
    m_pData = pData;

    m_pPage = new CMenuPage ( pManager, pMenu, MENUPAGE_REORDER );
    m_pPage->SetTitle ( "Checkpoint order" );
    m_pPage->SetMoveCallback ( Callback_Move );
    m_pPage->SetEscapeCallback ( Callback_Escape );
    m_pPage->SetSelectCallback ( Callback_Select );

    m_bActive = false;
    m_bKeyDown = false;
    m_pCheckpoint = NULL;
}


void CCheckpointOrder::DoPulse ( void )
{
    if ( m_bActive && m_pCheckpoint )
    {
        CVector vecPosition;
        m_pCheckpoint->GetPosition ( vecPosition );
        vecPosition.fZ += 10.0f;

        C3DMarker* pMarker = g_pGame->Get3DMarkers ()->CreateMarker ( 0x2E42A, 5, &vecPosition, 10.0f, 0.2f );
        if ( pMarker )
        {
            pMarker->SetColor ( 0xFF );
        }
    }
}


bool CCheckpointOrder::IsActive ( void )
{
    return m_bActive;
}


void CCheckpointOrder::Callback_Select ( CMenuPage* pPage, CMenuItem* pItem )
{
    g_pCheckpointOrder->m_pCheckpoint = reinterpret_cast < CEditorCheckpoint* > ( pItem->GetData () );
}


void CCheckpointOrder::Callback_Escape ( CMenuPage* pPage )
{
    g_pCheckpointOrder->m_bActive = false;
    g_pEditor->GetMessageBox ()->SetVisible ( true );
}


bool CCheckpointOrder::ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam )
{
    if ( m_bActive )
    {
        bool bDown = false;
        switch ( uMsg )
        {
            case WM_KEYDOWN:
                bDown = true;

            case WM_KEYUP:
            {
                if ( wParam == VK_F6 )
                {
                    if ( bDown && !m_bKeyDown && m_pCheckpoint )
                    {
                        CVector vecPosition;
                        m_pCheckpoint->GetPosition ( vecPosition );
                        vecPosition.fX += 10.0f;
                        vecPosition.fZ += 20.0f;
                        g_pEditor->GetManager ()->GetCamera ()->SetView ( &vecPosition, &CVector () );
                    }

                    m_bKeyDown = bDown;
                    return true;
                }

                break;
            }
        }
    }

    return false;
}
