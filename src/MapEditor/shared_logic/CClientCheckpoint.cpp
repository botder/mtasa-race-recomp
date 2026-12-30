#include "StdInc.h"

unsigned long CClientCheckpoint::m_ulLastIdentifier = 128;


bool IsPointNearPoint3D ( const CVector& vecPosition1, const CVector& vecPosition2, float fDistance )
{
    float fDistanceX = vecPosition2.fX - vecPosition1.fX;
    float fDistanceY = vecPosition2.fY - vecPosition1.fY;
    float fDistanceZ = vecPosition2.fZ - vecPosition1.fZ;
    return ( fDistanceX * fDistanceX + fDistanceY * fDistanceY + fDistanceZ * fDistanceZ <= fDistance * fDistance );
}


CClientCheckpoint::CClientCheckpoint ( CClientManager* pManager, CSlotArray < CCheckpoint >* pSlots, list < CClientCheckpoint* >* pList, unsigned long ulID, bool bStreamed )
{
    m_pManager = pManager;
    m_pSlots = pSlots;
    m_pList = pList;
    m_ulID = ulID;
    m_pSectorManager = NULL;
    m_pCheckpoint = NULL;
    m_bStreamedIn = !bStreamed;
    m_bVisible = true;
    m_ulColor = 0xFFFF0000;
    m_fSize = 4.0f;
    m_ulType = TYPE_NORMAL;
    m_bIcon = false;

    if ( bStreamed )
    {
        SetStreamer ( pManager->GetStreamer ()->GetSectorManager () );
    }
    else
    {
        Create ();
    }

    m_pList->push_back ( this );
}


unsigned long CClientCheckpoint::GetCheckpointType ( void )
{
    switch ( m_ulType )
    {
        case TYPE_NORMAL:
        case TYPE_ICON:
            return 0;

        case TYPE_CORONA:
            return 99;

        case TYPE_3:
            return 1;

        default:
            return 0;
    }
}


bool CClientCheckpoint::IsHit ( const CVector& vecPosition )
{
    if ( GetCheckpointType () != 0 && GetCheckpointType () != 99 )
    {
        return IsPointNearPoint3D ( m_vecPosition, vecPosition, m_fSize + 4.0f );
    }

    return IsPointNearPoint2D ( m_vecPosition, vecPosition, m_fSize + 4.0f );
}


bool CClientCheckpoint::IsHit ( CClientEntity* pEntity )
{
    if ( pEntity )
    {
        CVector vecPosition;
        pEntity->GetPosition ( vecPosition );
        return IsHit ( vecPosition );
    }

    return false;
}


void CClientCheckpoint::GetColor ( unsigned char& ucRed, unsigned char& ucGreen, unsigned char& ucBlue, unsigned char& ucAlpha )
{
    ucRed = static_cast < unsigned char > ( m_ulColor );
    ucGreen = static_cast < unsigned char > ( m_ulColor >> 8 );
    ucBlue = static_cast < unsigned char > ( m_ulColor >> 16 );
    ucAlpha = static_cast < unsigned char > ( m_ulColor >> 24 );
}


void CClientCheckpoint::Create ( unsigned long ulIdentifier )
{
    if ( !m_pCheckpoint )
    {
        int iSlot = m_pSlots->FindFreeSlot ();
        if ( iSlot > -1 )
        {
            if ( ulIdentifier == 0 )
            {
                ulIdentifier = ++m_ulLastIdentifier;
            }

            m_ulIdentifier = ulIdentifier;
            m_pCheckpoint = g_pGame->GetCheckpoints ()->CreateCheckpoint ( m_ulIdentifier, m_ulType, &m_vecPosition, &m_vecDirection, m_fSize, 0.2f, m_ulColor );
            if ( m_pCheckpoint )
            {
                m_pCheckpoint->SetRotateRate ( 0 );
                m_pSlots->Set ( iSlot, m_pCheckpoint );
            }
        }
    }
}


void CClientCheckpoint::StreamIn ( void )
{
    if ( m_pSectorManager && !m_bStreamedIn )
    {
        NotifyCreate ();

        if ( m_bVisible )
        {
            Create ();
        }
    }
}


void CClientCheckpoint::ReCreate ( void )
{
    if ( m_bStreamedIn && m_bVisible )
    {
        Destroy ();
        Create ();
    }
}


CClientCheckpoint::~CClientCheckpoint ( void )
{
    m_pManager->UnreferenceEntity ( this );
    m_pList->remove ( this );
    Destroy ();
}


void CClientCheckpoint::SetIcon ( bool bIcon )
{
    if ( m_bIcon != bIcon )
    {
        m_bIcon = bIcon;
        if ( bIcon )
        {
            if ( m_ulType == TYPE_NORMAL )
            {
                m_ulType = TYPE_ICON;
                ReCreate ();
            }
        }
        else
        {
            if ( m_ulType == TYPE_ICON )
            {
                m_ulType = TYPE_NORMAL;
                ReCreate ();
            }
        }
    }
}


void CClientCheckpoint::SetCheckpointType ( unsigned long ulType )
{
    switch ( ulType )
    {
        case 0:
            m_ulType = m_bIcon ? TYPE_ICON : TYPE_NORMAL;
            break;

        case 1:
            m_ulType = TYPE_3;
            break;

        case 99:
            m_ulType = TYPE_CORONA;
            break;

        default:
            m_ulType = m_bIcon ? TYPE_ICON : TYPE_NORMAL;
            break;
    }

    ReCreate ();
}


void CClientCheckpoint::SetNextPosition ( const CVector& vecPosition )
{
    m_vecNextPosition = vecPosition;
    m_vecDirection = m_vecNextPosition - m_vecPosition;
    m_vecDirection.Normalize ();
    ReCreate ();
}


void CClientCheckpoint::SetPosition ( const CVector& vecPosition )
{
    if ( m_vecPosition.fX != vecPosition.fX || m_vecPosition.fY != vecPosition.fY || m_vecPosition.fZ != vecPosition.fZ )
    {
        if ( m_vecNextPosition.fX != 0 && m_vecNextPosition.fY != 0 && m_vecNextPosition.fZ != 0 )
        {
            m_vecDirection = m_vecNextPosition - vecPosition;
            m_vecDirection.Normalize ();
        }

        m_vecPosition = vecPosition;
        if ( m_bStreamedIn && m_bVisible )
        {
            Destroy ();
            Create ( m_ulIdentifier );
        }

        UpdateStreamPosition ( vecPosition );
    }
}


void CClientCheckpoint::SetVisible ( bool bVisible )
{
    if ( m_bStreamedIn )
    {
        if ( !bVisible )
        {
            if ( m_bVisible )
            {
                Destroy ();
            }
        }
        else
        {
            if ( !m_bVisible )
            {
                Create ();
            }
        }
    }

    m_bVisible = bVisible;
}


void CClientCheckpoint::SetColor ( unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue, unsigned char ucAlpha )
{
    m_ulColor = ( ( ( ( ( ucAlpha << 8 ) | ucBlue ) << 8 ) | ucGreen ) << 8 ) | ucRed;
    if ( m_pCheckpoint )
    {
        m_pCheckpoint->SetColor ( m_ulColor );
        ReCreate ();
    }
}


void CClientCheckpoint::SetSize ( float fSize )
{
    m_fSize = fSize;
    if ( m_pCheckpoint )
    {
        m_pCheckpoint->SetSize ( fSize );
        ReCreate ();
    }
}


void CClientCheckpoint::StreamOut ( void )
{
    if ( m_pSectorManager && m_bStreamedIn )
    {
        NotifyDestroy ();
        Destroy ();
    }
}


void CClientCheckpoint::Destroy ( void )
{
    if ( m_pCheckpoint )
    {
        m_pSlots->Remove ( m_pCheckpoint, false );
        m_pCheckpoint->Remove ();
        m_pCheckpoint = NULL;
    }
}
