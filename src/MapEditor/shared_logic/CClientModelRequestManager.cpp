#include "StdInc.h"

CClientModelRequestManager::~CClientModelRequestManager ( void )
{
    list < SClientModelRequest* > ::iterator iter = m_Requests.begin ();
    for ( ; iter != m_Requests.end (); iter++ )
    {
        delete *iter;
    }

    m_Requests.clear ();
}


void CClientModelRequestManager::DoPulse ( void )
{
    if ( m_Requests.size () > 0 )
    {
        bool bRemoved = false;
        list < SClientModelRequest* > ::iterator iter = m_Requests.begin ();
        for ( ; iter != m_Requests.end (); iter++ )
        {
            CModelInfo* pModelInfo = g_pGame->GetModelInfo ( (*iter)->usModelID );
            if ( pModelInfo )
            {
                if ( pModelInfo->IsLoaded () )
                {
                    (*iter)->pEntity->ModelRequestCallback ( (*iter)->usModelID );
                    delete *iter;
                    *iter = NULL;
                    bRemoved = true;
                }
            }
            else
            {
                delete *iter;
                *iter = NULL;
                bRemoved = true;
            }
        }

        if ( bRemoved )
        {
            m_Requests.remove ( NULL );
        }
    }
}


void CClientModelRequestManager::Cancel ( CClientEntity* pEntity )
{
    if ( m_Requests.size () > 0 )
    {
        bool bRemoved = false;
        list < SClientModelRequest* > ::iterator iter = m_Requests.begin ();
        for ( ; iter != m_Requests.end (); iter++ )
        {
            if ( (*iter)->pEntity == pEntity )
            {
                delete *iter;
                *iter = NULL;
                bRemoved = true;
            }
        }

        if ( bRemoved )
        {
            m_Requests.remove ( NULL );
        }
    }
}


bool CClientModelRequestManager::Request ( unsigned short usModelID, CClientEntity* pEntity )
{
    CModelInfo* pModelInfo = g_pGame->GetModelInfo ( usModelID );
    if ( pModelInfo )
    {
        if ( pModelInfo->IsLoaded () )
        {
            return true;
        }

        pModelInfo->Request ( TRUE, FALSE );

        SClientModelRequest* pRequest = new SClientModelRequest;
        pRequest->usModelID = usModelID;
        pRequest->pEntity = pEntity;
        m_Requests.push_back ( pRequest );
    }

    return false;
}
