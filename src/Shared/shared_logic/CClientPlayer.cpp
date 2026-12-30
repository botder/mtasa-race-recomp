#include "StdInc.h"

CClientPlayer::CClientPlayer ( CClientManager* pManager, unsigned long ulID, bool bLocalPlayer )
{
    m_ulID = ulID;
    m_pManager = pManager;
    m_bLocalPlayer = bLocalPlayer;
    m_szNick = NULL;
    m_pModel = NULL;
    m_bMuted = false;
    m_bDead = !bLocalPlayer;
    m_ucAdminLevel = 0;
    m_bUnknown54 = false;

    if ( bLocalPlayer )
    {
        m_pModel = new CClientPlayerModel ( m_pManager, 0, true );
        if ( !pManager->GetPlayerManager ()->GetLocalPlayer () )
        {
            pManager->GetPlayerManager ()->SetLocalPlayer ( this );
        }
    }

    m_pManager->GetPlayerManager ()->AddToList ( this );
}


void CClientPlayer::SetNick ( const char* szNick )
{
    if ( szNick )
    {
        if ( m_szNick )
        {
            delete [] m_szNick;
        }

        m_szNick = new char [ strlen ( szNick ) + 1 ];
        strcpy ( m_szNick, szNick );
    }
}


CClientPlayerModel* CClientPlayer::LoadModel ( unsigned long ulModelID )
{
    if ( m_pModel )
    {
        delete m_pModel;
        m_pModel = NULL;
    }

    m_pModel = new CClientPlayerModel ( m_pManager, ulModelID, m_bLocalPlayer );
    if ( !m_bLocalPlayer )
    {
        m_pModel->GetGamePlayer ()->SetCantBeKnockedOffBike ( 1 );
    }

    return m_pModel;
}


void CClientPlayer::DeleteActions ( void )
{
    list < CClientPlayerAction* > ::iterator iter = m_Actions.begin ();
    for ( ; iter != m_Actions.end (); iter++ )
    {
        delete *iter;
    }

    m_Actions.clear ();
}


CClientPlayer::~CClientPlayer ( void )
{
    DeleteActions ();
    m_pManager->GetPlayerManager ()->RemoveFromList ( this );

    if ( m_szNick )
    {
        delete [] m_szNick;
    }

    if ( m_pModel )
    {
        delete m_pModel;
        m_pModel = NULL;
    }
}


void CClientPlayer::DoPulse ( void )
{
    if ( m_pModel )
    {
        m_pModel->StreamedInPulse ();
    }

    if ( m_Actions.size () > 0 )
    {
        list < CClientPlayerAction* > ::iterator iter = m_Actions.begin ();
        for ( ; iter != m_Actions.end (); iter++ )
        {
            (*iter)->DoPulse ();
            if ( (*iter)->CanBeDeleted () && !(*iter)->IsActive () )
            {
                delete *iter;
                *iter = NULL;
            }
        }

        m_Actions.remove ( NULL );
    }
}
