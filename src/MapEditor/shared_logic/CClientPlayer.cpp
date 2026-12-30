#include "StdInc.h"

CClientPlayer::CClientPlayer ( CClientManager* pManager, unsigned long ulID, bool bLocalPlayer )
{
    m_ulID = ulID;
    m_pManager = pManager;
    m_bLocalPlayer = bLocalPlayer;
    m_szNick = NULL;
    m_pModel = NULL;
    m_bUnknown1C = false;
    m_bUnknown1D = !bLocalPlayer;
    m_bUnknown14 = false;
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
