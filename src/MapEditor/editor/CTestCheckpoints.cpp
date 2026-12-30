#include "StdInc.h"

void CTestCheckpoints::SetVehicle ( unsigned short usVehicleID )
{
    if ( CClientVehicleManager::IsValidModel ( usVehicleID ) )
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
                    float fOldHeight = pVehicle->GetDistanceFromCentreOfMassToBaseOfModel ();
                    pVehicle->SetModel ( usVehicleID, false );

                    CVector vecPosition;
                    pVehicle->GetPosition ( vecPosition );
                    vecPosition += CVector ( 0, 0, pVehicle->GetDistanceFromCentreOfMassToBaseOfModel () - fOldHeight );
                    pVehicle->SetPosition ( vecPosition );
                    pVehicle->PlaceProperlyOnGround ();
                }
            }
        }
    }
}


void CTestCheckpoints::DoPulse ( void )
{
    if ( m_pCurrent )
    {
        m_pCurrent->SetVisible ( true );
        m_pCurrent->SetMarkerVisible ( true );

        CEditorCheckpoint* pNext = m_pCurrent->GetNext ();
        if ( pNext )
        {
            pNext->SetVisible ( true );
            pNext->SetMarkerVisible ( true );
            pNext->SetIcon ( true );
        }

        CClientPlayer* pPlayer = m_pManager->GetPlayerManager ()->GetLocalPlayer ();
        if ( pPlayer )
        {
            CClientPlayerModel* pModel = pPlayer->GetModel ();
            if ( pModel )
            {
                CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
                if ( pVehicle )
                {
                    if ( m_pCurrent->GetCheckpoint ()->IsHit ( pVehicle ) )
                    {
                        SetVehicle ( m_pCurrent->GetVehicle () );

                        m_pCurrent->SetVisible ( false );
                        m_pCurrent = m_pCurrent->GetNext ();
                        if ( m_pCurrent )
                        {
                            g_pGame->GetAudio ()->PlayFrontEndSound ( 43 );
                            m_pCurrent->SetIcon ( false );
                        }
                        else
                        {
                            g_pGame->GetAudio ()->PlayBeatTrack ( 11 );
                            g_pEditor->GetRaceEditor ()->GetTester ()->Stop ();
                        }
                    }
                }
            }
        }
    }
}


void CTestCheckpoints::Reset ( void )
{
    list < CEditorCheckpoint* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( *iter )
        {
            (*iter)->SetMarkerVisible ( false );
        }
    }

    m_List.clear ();
    m_pCurrent = NULL;
}


CTestCheckpoints::~CTestCheckpoints ( void )
{
    Reset ();
}


CTestCheckpoints::CTestCheckpoints ( CClientManager* pManager, CEditorData* pData )
{
    m_pManager = pManager;
    m_pData = pData;
    m_pCurrent = NULL;
}


void CTestCheckpoints::Start ( int iFirst )
{
    Reset ();

    int iIndex = 0;
    CEditorCheckpoint* pCheckpoint = m_pData->GetFirstCheckpoint ();
    while ( pCheckpoint )
    {
        if ( iIndex >= iFirst )
        {
            m_List.push_back ( pCheckpoint );
            if ( !m_pCurrent )
            {
                m_pCurrent = pCheckpoint;
            }
        }

        pCheckpoint = pCheckpoint->GetNext ();
        iIndex++;
    }
}
