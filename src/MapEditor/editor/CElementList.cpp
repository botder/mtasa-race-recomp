#include "StdInc.h"

void CElementList::DoPulse ( void )
{
    if ( m_bActive )
    {
        CMenuItem* pItem = m_pPage->GetSelected ();
        if ( pItem )
        {
            CEditorElement* pElement = reinterpret_cast < CEditorElement* > ( pItem->GetData () );
            if ( pElement )
            {
                float fRadius = 0;
                CVector vecPosition;
                pElement->GetPosition ( vecPosition );

                CBoundingBox* pBoundingBox = NULL;
                if ( pElement->GetType () == ELEMENT_OBJECT )
                {
                    pBoundingBox = static_cast < CClientObject* > ( pElement->GetEntity () )->GetBoundingBox ();
                }
                else if ( pElement->GetType () == ELEMENT_SPAWNPOINT )
                {
                    pBoundingBox = static_cast < CClientVehicle* > ( pElement->GetEntity () )->GetBoundingBox ();
                }

                if ( pBoundingBox )
                {
                    fRadius = pBoundingBox->fRadius;
                    vecPosition.fZ += fRadius;
                }

                vecPosition.fZ += 1.5f;

                C3DMarker* pMarker = g_pGame->Get3DMarkers ()->CreateMarker ( 12345, 5, &vecPosition, fRadius * 0.5f, 0.2f );
                if ( pMarker )
                {
                    pMarker->SetColor ( 0xFF0000 );
                }
            }
        }
    }
}


void CElementList::Callback_Select ( CMenuPage* pPage, CMenuItem* pItem )
{
    if ( pItem )
    {
        CEditorElement* pElement = reinterpret_cast < CEditorElement* > ( pItem->GetData () );
        if ( pElement )
        {
            CVector vecPosition;
            pElement->GetPosition ( vecPosition );

            float fSize = 0;
            switch ( pElement->GetType () )
            {
                case ELEMENT_SPAWNPOINT:
                    vecPosition.fZ += 1.5f;

                case ELEMENT_CHECKPOINT:
                    vecPosition.fZ += 5.5f;

                case ELEMENT_PICKUP:
                    fSize = 2.0f;
                    vecPosition.fZ += 2.0f;
                    break;
            }

            C3DMarker* pMarker = g_pGame->Get3DMarkers ()->CreateMarker ( 0x494D, 5, &vecPosition, fSize * 0.5f, 0.2f );
            if ( pMarker )
            {
                pMarker->SetColor ( 0xFF00 );
            }
        }
    }
}


void CElementList::Callback_Show ( CMenuPage* pPage )
{
}


void CElementList::Callback_Escape ( CMenuPage* pPage )
{
    g_pEditor->GetElementList ()->m_bActive = false;
}


CElementList::CElementList ( CClientManager* pManager, CEditorData* pData, CMenu* pMenu )
{
    m_pManager = pManager;
    m_pData = pData;
    m_pMenu = pMenu;

    m_pPage = new CMenuPage ( m_pManager, m_pMenu, MENUPAGE_LIST );
    m_pPage->SetTitle ( "Objects" );
    m_pPage->SetSelectCallback ( Callback_Select );
    m_pPage->SetShowCallback ( Callback_Show );
    m_pPage->SetEscapeCallback ( Callback_Escape );
}


CElementList::~CElementList ( void )
{
    delete m_pPage;
}


void CElementList::Show ( int iType )
{
    m_bActive = true;
    m_iType = iType;
    m_pPage->DeleteAll ();

    switch ( iType )
    {
        case ELEMENT_NONE:
            m_pPage->SetTitle ( "Objects [all]" );
            break;

        case ELEMENT_CHECKPOINT:
            m_pPage->SetTitle ( "Objects [checkpoints]" );
            break;

        case ELEMENT_OBJECT:
            m_pPage->SetTitle ( "Objects [objects]" );
            break;

        case ELEMENT_PICKUP:
            m_pPage->SetTitle ( "Objects [pickups]" );
            break;

        case ELEMENT_SPAWNPOINT:
            m_pPage->SetTitle ( "Objects [spawnpoints]" );
            break;

        default:
            m_pPage->SetTitle ( "Objects [eh?]" );
            break;
    }

    char szName [ 64 ];
    list < CEditorElement* > ::iterator iter;
    CEditorElement* pElement = m_pData->First ( iter );
    while ( pElement )
    {
        if ( iType == ELEMENT_NONE || iType == pElement->GetType () )
        {
            CMenuItem* pItem = m_pPage->AddItem ( Callback_Item );
            if ( pItem )
            {
                pItem->SetText ( pElement->GetName ( szName, 64 ) );
                pItem->SetData ( pElement );
            }
        }

        pElement = m_pData->Next ( iter );
    }

    m_pMenu->SetPage ( m_pPage );
}


void CElementList::Refresh ( void )
{
    m_bActive = false;
    Show ( m_iType );
    m_pMenu->Back ();
    m_bActive = false;
}


void CElementList::Callback_Edited ( bool bPlaced )
{
    if ( g_pEditor->GetElementList ()->m_bActive && bPlaced )
    {
        g_pEditor->GetElementList ()->Show ( g_pEditor->GetElementList ()->m_iType );
        g_pEditor->GetMenu ()->Back ();
    }
}


void CElementList::Callback_Item ( CMenuItem* pItem )
{
    if ( pItem )
    {
        CEditorElement* pElement = reinterpret_cast < CEditorElement* > ( pItem->GetData () );
        if ( pElement )
        {
            g_pEditor->GetElementList ()->m_bActive = false;
            g_pEditor->GetRaceEditor ()->GetElementEdit ()->SetCallback ( Callback_Edited );
            g_pEditor->GetRaceEditor ()->GetElementEdit ()->Select ( pElement );
        }
    }
}
