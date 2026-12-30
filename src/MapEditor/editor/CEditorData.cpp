#include "StdInc.h"


void CEditorData::Draw ( void )
{
    m_pPickupManager->Draw ();

    if ( !g_pEditor->GetRaceEditor ()->GetTester ()->IsTesting () )
    {
        unsigned int uiIndex = 1;
        CEditorCheckpoint* pCheckpoint = m_pFirstCheckpoint;
        while ( pCheckpoint )
        {
            if ( pCheckpoint->IsVisible () )
            {
                CVector vecPosition;
                pCheckpoint->GetPosition ( vecPosition );

                char szText [ 48 ];
                sprintf ( szText, "Checkpoint #%u\n", uiIndex );
                g_pCore->GetGraphics ()->DrawText3D ( vecPosition.fX, vecPosition.fY, vecPosition.fZ + 5.0f, 0xFFFFFFFF, szText, 3.0f );

                if ( pCheckpoint->GetVehicle () > 0 )
                {
                    CModelInfo* pModelInfo = g_pGame->GetModelInfo ( pCheckpoint->GetVehicle () );
                    if ( pModelInfo )
                    {
                        char* szName = pModelInfo->GetNameIfVehicle ();
                        if ( szName )
                        {
                            g_pCore->GetGraphics ()->DrawText3D ( vecPosition.fX, vecPosition.fY, vecPosition.fZ + 4.0f, 0xFFFFFFFF, szName, 3.0f );
                        }
                    }
                }
            }

            pCheckpoint = pCheckpoint->GetNext ();
            uiIndex++;
        }
    }
}


CEditorCheckpoint* CEditorData::CreateCheckpoint ( void )
{
    return new CEditorCheckpoint ( m_pManager, this );
}


CEditorObject* CEditorData::CreateObject ( unsigned short usModelID )
{
    return new CEditorObject ( m_pManager, &m_List, usModelID );
}


CEditorPickup* CEditorData::CreatePickup ( CPickup* pPickup )
{
    return new CEditorPickup ( m_pManager, m_pPickupManager, &m_List, pPickup );
}


CEditorCheckpoint* CEditorData::GetLastCheckpoint ( void )
{
    CEditorCheckpoint* pCheckpoint = m_pFirstCheckpoint;
    CEditorCheckpoint* pLast = pCheckpoint;
    while ( pCheckpoint )
    {
        pLast = pCheckpoint;
        pCheckpoint = pCheckpoint->GetNext ();
    }

    return pLast;
}


CEditorCheckpoint* CEditorData::GetPreviousCheckpoint ( CEditorCheckpoint* pCheckpoint )
{
    if ( pCheckpoint )
    {
        CEditorCheckpoint* pCurrent = m_pFirstCheckpoint;
        CEditorCheckpoint* pPrevious = NULL;
        while ( pCurrent )
        {
            if ( pCurrent == pCheckpoint )
            {
                return pPrevious;
            }

            pPrevious = pCurrent;
            pCurrent = pCurrent->GetNext ();
        }
    }

    return NULL;
}


void CEditorData::SetFirstCheckpoint ( CEditorCheckpoint* pCheckpoint )
{
    m_pFirstCheckpoint = pCheckpoint;
}


void CEditorData::UpdateCheckpoints ( void )
{
    CEditorCheckpoint* pCheckpoint = m_pFirstCheckpoint;
    if ( pCheckpoint )
    {
        CEditorCheckpoint* pLast = NULL;
        while ( pCheckpoint )
        {
            CEditorCheckpoint* pNext = pCheckpoint->GetNext ();
            pCheckpoint->SetNext ( pNext );
            pLast = pCheckpoint;
            pCheckpoint = pNext;
        }

        // The last corona points away from the one before it
        if ( pLast && pLast->GetCheckpointType () == CClientCheckpoint::TYPE_CORONA )
        {
            CEditorCheckpoint* pPrevious = GetPreviousCheckpoint ( pLast );
            if ( pPrevious )
            {
                CVector vecPosition;
                pPrevious->GetPosition ( vecPosition );
                pLast->SetNextPosition ( vecPosition );
            }
            else
            {
                CVector vecPosition;
                pLast->SetNextPosition ( vecPosition );
            }
        }
    }
}


void CEditorData::SetWeather ( unsigned long ulWeather )
{
    if ( ulWeather <= 9 )
    {
        m_ulWeather = ulWeather;
    }
}


unsigned char CEditorData::GetHour ( void )
{
    return m_ucHour;
}


unsigned char CEditorData::GetMinute ( void )
{
    return m_ucMinute;
}


void CEditorData::SetTime ( unsigned char ucHour, unsigned char ucMinute )
{
    if ( ucHour < 24 )
    {
        m_ucHour = ucHour;
    }

    if ( ucMinute < 60 )
    {
        m_ucMinute = ucMinute;
    }
}


void CEditorData::Delete ( CEditorElement* pElement )
{
    if ( pElement )
    {
        CEditorCamera* pCamera = g_pEditor->GetRaceEditor ()->GetCamera ();
        if ( pCamera->GetSelected () == pElement )
        {
            pCamera->SetSelected ( NULL );
        }

        delete pElement;
    }
}


bool CEditorData::LoadOptions ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "time", 0 );
    char szBuffer [ 256 ];
    if ( pSubNode )
    {
        pSubNode->GetTagContent ( szBuffer, 256 );

        char* szHour = strtok ( szBuffer, ":" );
        char* szMinute = strtok ( NULL, ":" );
        if ( !szHour || !szMinute )
        {
            return false;
        }

        unsigned int uiHour = atol ( szHour );
        unsigned int uiMinute = atol ( szMinute );
        if ( uiHour > 23 || uiMinute > 59 )
        {
            return false;
        }

        m_ucHour = uiHour;
        m_ucMinute = uiMinute;
    }
    else
    {
        m_ucHour = 12;
        m_ucMinute = 0;
    }

    pSubNode = pNode->FindSubNode ( "weather", 0 );
    if ( pSubNode )
    {
        unsigned int uiWeather = 0;
        if ( !pSubNode->GetTagContent ( uiWeather ) || uiWeather > 9 )
        {
            return false;
        }

        m_ulWeather = uiWeather;
    }
    else
    {
        m_ulWeather = 0;
    }

    pSubNode = pNode->FindSubNode ( "respawn", 0 );
    if ( pSubNode )
    {
        pSubNode->GetTagContent ( szBuffer, 256 );

        m_iRespawn = RESPAWN_TIMELIMIT;
        if ( stricmp ( szBuffer, "none" ) == 0 )
        {
            m_iRespawn = RESPAWN_NONE;
        }
        else if ( stricmp ( szBuffer, "timelimit" ) == 0 )
        {
            m_iRespawn = RESPAWN_TIMELIMIT;
        }
        else if ( stricmp ( szBuffer, "waves" ) == 0 )
        {
            m_iRespawn = RESPAWN_WAVES;
        }
    }

    pSubNode = pNode->FindSubNode ( "respawntime", 0 );
    if ( pSubNode )
    {
        unsigned int uiRespawnTime = 10;
        pSubNode->GetTagContent ( uiRespawnTime );
        if ( uiRespawnTime > 255 )
        {
            uiRespawnTime = 255;
        }

        m_ulRespawnTime = uiRespawnTime * 1000;
    }

    pSubNode = pNode->FindSubNode ( "duration", 0 );
    if ( pSubNode )
    {
        unsigned int uiDuration = 0;
        pSubNode->GetTagContent ( uiDuration );
        m_ulDuration = uiDuration * 1000;
    }

    return true;
}


void CEditorData::SaveOptions ( CXMLNode* pNode )
{
    CXMLNode* pOptions = pNode->CreateSubNode ( "options" );

    if ( m_ucHour != 12 || m_ucMinute != 0 )
    {
        pOptions->CreateSubNode ( "time" )->SetTagContentf ( "%u:%u", m_ucHour, m_ucMinute );
    }

    if ( m_ulWeather != 0 )
    {
        pOptions->CreateSubNode ( "weather" )->SetTagContent ( static_cast < unsigned int > ( m_ulWeather ) );
    }

    CXMLNode* pRespawn = pOptions->CreateSubNode ( "respawn" );
    switch ( m_iRespawn )
    {
        case RESPAWN_WAVES:
            pRespawn->SetTagContent ( "waves" );
            break;

        case RESPAWN_TIMELIMIT:
            pRespawn->SetTagContent ( "timelimit" );
            break;

        case RESPAWN_NONE:
            pRespawn->SetTagContent ( "none" );
            break;
    }

    if ( m_ulRespawnTime != 5000 )
    {
        pOptions->CreateSubNode ( "respawntime" )->SetTagContent ( static_cast < unsigned int > ( m_ulRespawnTime / 1000 ) );
    }

    if ( m_ulDuration != 0 )
    {
        pOptions->CreateSubNode ( "duration" )->SetTagContent ( static_cast < unsigned int > ( m_ulDuration / 1000 ) );
    }
}


void CEditorData::AddCheckpoint ( CEditorCheckpoint* pCheckpoint )
{
    pCheckpoint->SetNext ( NULL );

    if ( m_pFirstCheckpoint )
    {
        CEditorCheckpoint* pLast = GetLastCheckpoint ();
        if ( pLast )
        {
            pLast->SetNext ( pCheckpoint );
        }
    }
    else
    {
        m_pFirstCheckpoint = pCheckpoint;
    }
}


void CEditorData::RemoveCheckpoint ( CEditorCheckpoint* pCheckpoint )
{
    if ( pCheckpoint )
    {
        CEditorCheckpoint* pPrevious = GetPreviousCheckpoint ( pCheckpoint );
        if ( pPrevious )
        {
            pPrevious->SetNext ( pCheckpoint->GetNext () );
        }
        else if ( pCheckpoint == m_pFirstCheckpoint )
        {
            m_pFirstCheckpoint = pCheckpoint->GetNext ();
        }

        pCheckpoint->SetNext ( NULL );
    }
}


CEditorSpawnpoint* CEditorData::GetSpawnpoint ( void )
{
    list < CEditorElement* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( (*iter)->GetType () == ELEMENT_SPAWNPOINT )
        {
            return static_cast < CEditorSpawnpoint* > ( *iter );
        }
    }

    return NULL;
}


void CEditorData::SetVehicle ( unsigned long ulVehicleID )
{
    m_ulVehicleID = ulVehicleID;

    list < CEditorElement* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( *iter && (*iter)->GetType () == ELEMENT_SPAWNPOINT )
        {
            static_cast < CEditorSpawnpoint* > ( *iter )->SetVehicle ( m_ulVehicleID );
        }
    }
}


unsigned int CEditorData::CountSpawnpoints ( void )
{
    unsigned int uiCount = 0;
    list < CEditorElement* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( *iter && (*iter)->GetType () == ELEMENT_SPAWNPOINT )
        {
            uiCount++;
        }
    }

    return uiCount;
}


unsigned int CEditorData::CountCheckpoints ( void )
{
    unsigned int uiCount = 0;
    list < CEditorElement* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( *iter && (*iter)->GetType () == ELEMENT_CHECKPOINT )
        {
            uiCount++;
        }
    }

    return uiCount;
}


void CEditorData::ReCreateObjects ( void )
{
    list < CEditorElement* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( *iter && (*iter)->GetType () == ELEMENT_OBJECT )
        {
            static_cast < CEditorObject* > ( *iter )->ReCreate ();
        }
    }
}


CEditorElement* CEditorData::Find ( void* pGameEntity )
{
    list < CEditorElement* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( *iter )
        {
            if ( (*iter)->GetType () == ELEMENT_OBJECT )
            {
                if ( static_cast < CClientObject* > ( (*iter)->GetEntity () )->GetGameObject () == pGameEntity )
                {
                    return *iter;
                }
            }
            else if ( (*iter)->GetType () == 5 )
            {
                // Never reached: no element has this type
                char* pVehicle = *reinterpret_cast < char** > ( reinterpret_cast < char* > ( (*iter)->GetEntity () ) + 0x18 );
                if ( pVehicle == pGameEntity || pVehicle == static_cast < char* > ( pGameEntity ) - 4 )
                {
                    return *iter;
                }
            }
            else if ( (*iter)->GetType () == ELEMENT_OBJECT )
            {
                void* pVehicle = static_cast < CClientVehicle* > ( (*iter)->GetEntity () )->GetGameVehicle ();
                if ( pVehicle && pVehicle == pGameEntity )
                {
                    return *iter;
                }
            }
        }
    }

    return NULL;
}


CEditorElement* CEditorData::FindNearest ( const CVector& vecPosition, float* pfDistance )
{
    CEditorElement* pNearest = NULL;
    float fNearest = 100000.0f;

    list < CEditorElement* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( *iter )
        {
            CVector vecElement;
            (*iter)->GetPosition ( vecElement );
            float fDistance = DistanceBetweenPoints3D ( vecPosition, vecElement );
            if ( fDistance < fNearest )
            {
                pNearest = *iter;
                fNearest = fDistance;
            }
        }
    }

    if ( pfDistance )
    {
        *pfDistance = fNearest;
    }

    return pNearest;
}


CEditorElement* CEditorData::FindNearest ( const CVector& vecPosition, float* pfDistance, int iType, unsigned int* puiIndex )
{
    CEditorElement* pNearest = NULL;
    float fNearest = 100000.0f;
    unsigned int uiIndex = 0;
    unsigned int uiNearest = 0;

    list < CEditorElement* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( *iter && (*iter)->GetType () == iType )
        {
            CVector vecElement;
            (*iter)->GetPosition ( vecElement );
            float fDistance = DistanceBetweenPoints3D ( vecPosition, vecElement );
            if ( fDistance < fNearest )
            {
                pNearest = *iter;
                fNearest = fDistance;
                uiNearest = uiIndex;
            }

            uiIndex++;
        }
    }

    if ( pfDistance )
    {
        *pfDistance = fNearest;
    }

    if ( puiIndex )
    {
        *puiIndex = uiNearest;
    }

    return pNearest;
}


void CEditorData::SetVisible ( bool bVisible )
{
    list < CEditorElement* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( *iter )
        {
            (*iter)->SetVisible ( bVisible );
        }
    }
}


void CEditorData::SetVisible ( bool bVisible, int iType )
{
    list < CEditorElement* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( *iter && (*iter)->GetType () == iType )
        {
            (*iter)->SetVisible ( bVisible );
        }
    }
}


void CEditorData::SetIcons ( bool bIcons )
{
    list < CEditorElement* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( *iter && (*iter)->GetType () == ELEMENT_CHECKPOINT )
        {
            static_cast < CEditorCheckpoint* > ( *iter )->SetIcon ( bIcons );
        }
    }
}


bool CEditorData::Save ( const char* szFilename )
{
    CXMLFile* pFile = g_pCore->GetXML ()->CreateXML ( szFilename );
    if ( pFile )
    {
        CXMLNode* pRoot = pFile->CreateRootNode ( "map" );
        pRoot->GetAttributes ()->Create ( "mod", "race" );
        pRoot->GetAttributes ()->Create ( "version", "1.0" );

        m_pMetaInfo->Save ( pRoot );
        SaveOptions ( pRoot );

        list < CEditorElement* > ::iterator iter = m_List.begin ();
        for ( ; iter != m_List.end (); iter++ )
        {
            if ( *iter && (*iter)->GetType () == ELEMENT_SPAWNPOINT )
            {
                (*iter)->Save ( pRoot );
            }
        }

        // The order of the checkpoints matters
        CEditorCheckpoint* pCheckpoint = m_pFirstCheckpoint;
        while ( pCheckpoint )
        {
            pCheckpoint->Save ( pRoot );
            pCheckpoint = pCheckpoint->GetNext ();
        }

        for ( iter = m_List.begin (); iter != m_List.end (); iter++ )
        {
            if ( *iter && (*iter)->GetType () == ELEMENT_OBJECT )
            {
                (*iter)->Save ( pRoot );
            }
        }

        for ( iter = m_List.begin (); iter != m_List.end (); iter++ )
        {
            if ( *iter && (*iter)->GetType () == ELEMENT_PICKUP )
            {
                (*iter)->Save ( pRoot );
            }
        }

        pFile->Write ();
        g_pEditor->GetRaceEditor ()->SetModified ( false );
        delete pFile;
        return true;
    }

    return false;
}


void CEditorData::Reset ( void )
{
    g_pEditor->GetRaceEditor ()->GetTester ()->Reset ();
    g_pEditor->GetRaceEditor ()->GetCamera ()->SetSelected ( NULL );

    DeleteAll ();

    CEditorCheckpoint::ResetNames ();
    CEditorObject::ResetNames ();
    CEditorPickup::ResetNames ();
    CEditorSpawnpoint::ResetNames ();

    m_ulVehicleID = 522;
    m_ulWeather = 0;
    m_ucHour = 12;
    m_ucMinute = 0;
    m_iRespawn = RESPAWN_TIMELIMIT;
    m_ulRespawnTime = 5000;
    m_ulDuration = 0;
    m_pMetaInfo->Reset ();
}


CEditorElement* CEditorData::First ( list < CEditorElement* > ::iterator& iter )
{
    if ( m_List.size () > 0 )
    {
        iter = m_List.begin ();
        return *m_List.begin ();
    }

    return NULL;
}


CEditorElement* CEditorData::Next ( list < CEditorElement* > ::iterator& iter )
{
    iter++;
    if ( iter != m_List.end () )
    {
        return *iter;
    }

    return NULL;
}


CEditorSpawnpoint* CEditorData::CreateSpawnpoint ( void )
{
    if ( CountSpawnpoints () < 100 )
    {
        return new CEditorSpawnpoint ( m_pManager, &m_List, m_ulVehicleID );
    }

    return NULL;
}


void CEditorData::Remove ( CEditorElement* pElement )
{
    if ( pElement )
    {
        m_List.remove ( pElement );

        if ( pElement->GetType () == ELEMENT_CHECKPOINT )
        {
            RemoveCheckpoint ( static_cast < CEditorCheckpoint* > ( pElement ) );
        }
    }
}


CEditorData::CEditorData ( CClientManager* pManager, CPickupManager* pPickupManager )
{
    m_pManager = pManager;
    m_pPickupManager = pPickupManager;
    m_pMetaInfo = new CMetaInfo;
    m_ulVehicleID = 522;
    m_pFirstCheckpoint = NULL;
    m_ulWeather = 0;
    m_ucHour = 12;
    m_ucMinute = 0;
    m_iRespawn = RESPAWN_TIMELIMIT;
    m_ulRespawnTime = 5000;
    m_ulDuration = 0;
}


CEditorData::~CEditorData ( void )
{
    DeleteAll ();

    if ( m_pMetaInfo )
    {
        delete m_pMetaInfo;
    }
}


void CEditorData::Add ( CEditorElement* pElement )
{
    if ( pElement )
    {
        list < CEditorElement* > ::iterator iter = m_List.begin ();
        for ( ; iter != m_List.end (); iter++ )
        {
            if ( *iter == pElement )
            {
                return;
            }
        }
    }

    m_List.push_back ( pElement );

    if ( pElement->GetType () == ELEMENT_CHECKPOINT )
    {
        AddCheckpoint ( static_cast < CEditorCheckpoint* > ( pElement ) );
    }
}


bool CEditorData::LoadElement ( CXMLNode* pNode )
{
    char szName [ 256 ];
    pNode->GetTagName ( szName, 256 );

    if ( stricmp ( szName, "meta" ) == 0 )
    {
        return m_pMetaInfo->Load ( pNode );
    }
    else if ( stricmp ( szName, "options" ) == 0 )
    {
        return LoadOptions ( pNode );
    }

    CEditorElement* pElement = NULL;
    if ( stricmp ( szName, "checkpoint" ) == 0 )
    {
        pElement = CreateCheckpoint ();
    }
    else if ( stricmp ( szName, "spawnpoint" ) == 0 )
    {
        pElement = CreateSpawnpoint ();
    }
    else if ( stricmp ( szName, "object" ) == 0 )
    {
        pElement = CreateObject ( 5393 );
    }
    else if ( stricmp ( szName, "pickup" ) == 0 )
    {
        pElement = CreatePickup ( NULL );
    }

    if ( pElement )
    {
        if ( pElement->Load ( pNode ) )
        {
            Add ( pElement );
        }
        else
        {
            delete pElement;
            return false;
        }
    }

    return true;
}


bool CEditorData::LoadElements ( CXMLNode* pNode )
{
    unsigned int uiCount = pNode->GetSubNodeCount ();
    for ( unsigned int i = 0; i < uiCount; i++ )
    {
        CXMLNode* pSubNode = pNode->GetSubNode ( i );
        if ( pSubNode )
        {
            if ( !LoadElement ( pSubNode ) )
            {
                return false;
            }
        }
    }

    return true;
}


bool CEditorData::Load ( const char* szFilename )
{
    bool bSuccess = false;

    CXMLFile* pFile = g_pCore->GetXML ()->CreateXML ( szFilename );
    if ( pFile )
    {
        if ( pFile->Parse () )
        {
            CXMLNode* pRoot = pFile->GetRootNode ();
            if ( pRoot )
            {
                bSuccess = LoadElements ( pRoot );
            }

            delete pFile;

            if ( bSuccess )
            {
                CEditorSpawnpoint* pSpawnpoint = GetSpawnpoint ();
                if ( pSpawnpoint )
                {
                    CVector vecPosition;
                    pSpawnpoint->GetPosition ( vecPosition );
                    vecPosition.fX += 10.0f;
                    vecPosition.fZ += 20.0f;
                    g_pEditor->GetManager ()->GetCamera ()->SetView ( &vecPosition, &CVector () );
                    m_ulVehicleID = pSpawnpoint->GetVehicle ();
                }

                CEditorCheckpoint* pLast = m_pFirstCheckpoint;
                CEditorCheckpoint* pCheckpoint = m_pFirstCheckpoint;
                while ( pCheckpoint )
                {
                    pLast = pCheckpoint;
                    pCheckpoint = pCheckpoint->GetNext ();
                }

                if ( pLast && pLast->GetCheckpointType () == CClientCheckpoint::TYPE_NORMAL )
                {
                    pLast->SetNext ( NULL );
                    pLast->SetCheckpointType ( CClientCheckpoint::TYPE_NONE );
                }

                g_pEditor->GetRaceEditor ()->SetModified ( false );
                return bSuccess;
            }
        }
    }

    Reset ();
    return bSuccess;
}


CEditorCheckpoint* CEditorData::GetFirstCheckpoint ( void )
{
    return m_pFirstCheckpoint;
}


unsigned long CEditorData::GetVehicle ( void )
{
    return m_ulVehicleID;
}


CMetaInfo* CEditorData::GetMetaInfo ( void )
{
    return m_pMetaInfo;
}


unsigned long CEditorData::GetWeather ( void )
{
    return m_ulWeather;
}
