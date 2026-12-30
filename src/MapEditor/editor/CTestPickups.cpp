#include "StdInc.h"

void CTestPickups::Use ( CEditorPickup* pPickup )
{
    pPickup->Use ();
    m_pLastUsed = pPickup;
    g_pGame->GetAudio ()->PlayFrontEndSound ( 43 );

    if ( pPickup->GetRespawnTime () > 0 )
    {
        pPickup->SetHiddenUntil ( pPickup->GetRespawnTime () + clock () );
        pPickup->SetVisible ( false );
    }
}


void CTestPickups::DoPulse ( void )
{
    CClientPlayer* pPlayer = m_pManager->GetPlayerManager ()->GetLocalPlayer ();
    if ( pPlayer )
    {
        CClientPlayerModel* pModel = pPlayer->GetModel ();
        if ( pModel )
        {
            CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
            if ( pVehicle )
            {
                CVector vecPosition;
                pVehicle->GetPosition ( vecPosition );

                list < CEditorPickup* > ::iterator iter = m_List.begin ();
                for ( ; iter != m_List.end (); iter++ )
                {
                    if ( (*iter)->GetHiddenUntil () > 0 && (*iter)->GetHiddenUntil () <= clock () )
                    {
                        if ( *iter == m_pLastUsed )
                        {
                            m_pLastUsed = NULL;
                        }

                        (*iter)->SetVisible ( true );
                    }

                    if ( *iter && (*iter)->IsHit ( vecPosition ) && (*iter)->IsVisible () && *iter != m_pLastUsed )
                    {
                        Use ( *iter );
                    }
                }
            }
        }
    }
}


void CTestPickups::Reset ( void )
{
    m_List.clear ();
    m_pLastUsed = NULL;
}


CTestPickups::~CTestPickups ( void )
{
    Reset ();
}


CTestPickups::CTestPickups ( CClientManager* pManager, CEditorData* pData )
{
    m_pManager = pManager;
    m_pData = pData;
    m_pLastUsed = NULL;
}


void CTestPickups::Start ( void )
{
    Reset ();

    list < CEditorElement* > ::iterator iter;
    CEditorElement* pElement = m_pData->First ( iter );
    while ( pElement )
    {
        if ( pElement->GetType () == ELEMENT_PICKUP )
        {
            CEditorPickup* pPickup = static_cast < CEditorPickup* > ( pElement );
            pPickup->SetVisible ( true );
            m_List.push_back ( pPickup );
        }

        pElement = m_pData->Next ( iter );
    }
}
