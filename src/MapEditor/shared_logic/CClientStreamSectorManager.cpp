#include "StdInc.h"

CClientStreamSectorManager::CClientStreamSectorManager ( float fWorldSize, float fSectorSize, unsigned int uiMaxElements )
{
    m_fWorldSize = fWorldSize;
    m_fSectorSize = fSectorSize;
    m_uiMaxElements = uiMaxElements;
    m_uiCurrentRow = 0xFFFF;
    m_uiCurrentColumn = 0xFFFF;
    m_uiStreamedIn = 0;

    m_uiCount = static_cast < unsigned int > ( ceil ( fWorldSize / fSectorSize * 2 ) );
    m_ppRows = new CClientStreamSectorRow* [ m_uiCount ];
    memset ( m_ppRows, 0, m_uiCount * sizeof ( CClientStreamSectorRow* ) );
}


CClientStreamSectorManager::~CClientStreamSectorManager ( void )
{
    DeleteAll ();
    delete [] m_ppRows;
}


float CClientStreamSectorManager::GetWorldSize ( void )
{
    return m_fWorldSize;
}


float CClientStreamSectorManager::GetSectorSize ( void )
{
    return m_fSectorSize;
}


void CClientStreamSectorManager::DeleteAll ( void )
{
    for ( unsigned int i = 0; i < m_uiCount; i++ )
    {
        if ( m_ppRows [ i ] )
        {
            delete m_ppRows [ i ];
        }
    }

    memset ( m_ppRows, 0, m_uiCount * sizeof ( CClientStreamSectorRow* ) );
    m_ActiveSectors.clear ();
}


void CClientStreamSectorManager::Remove ( CClientStreamSector* pSector )
{
    unsigned int uiRow = pSector->GetRow ();
    unsigned int uiColumn = pSector->GetColumn ();

    m_ActiveSectors.remove ( pSector );
    m_ppRows [ uiRow ]->Set ( uiColumn, NULL );
}


CClientStreamSector* CClientStreamSectorManager::FindOrCreate ( unsigned int uiRow, unsigned int uiColumn )
{
    if ( uiRow < m_uiCount && uiColumn < m_uiCount )
    {
        CClientStreamSectorRow* pRow = m_ppRows [ uiRow ];
        if ( !pRow )
        {
            pRow = new CClientStreamSectorRow ( m_uiCount );
            m_ppRows [ uiRow ] = pRow;
        }

        CClientStreamSector* pSector = pRow->Get ( uiColumn );
        if ( !pSector )
        {
            pSector = new CClientStreamSector ( this, uiRow, uiColumn );
            pRow->Set ( uiColumn, pSector );

            // Is it next to the current sector?
            if ( ( uiRow == m_uiCurrentRow - 1 || uiRow == m_uiCurrentRow || uiRow == m_uiCurrentRow + 1 ) &&
                 ( uiColumn == m_uiCurrentColumn - 1 || uiColumn == m_uiCurrentColumn || uiColumn == m_uiCurrentColumn + 1 ) )
            {
                pSector->Activate ();
                m_ActiveSectors.push_back ( pSector );
            }
        }

        return pSector;
    }

    return NULL;
}


void CClientStreamSectorManager::SetCurrentSector ( unsigned int uiRow, unsigned int uiColumn )
{
    if ( uiRow != m_uiCurrentRow || uiColumn != m_uiCurrentColumn )
    {
        list < CClientStreamSector* > NewSectors;

        unsigned int uiStartRow = 0;
        if ( uiRow > 0 ) uiStartRow = uiRow - 1;
        unsigned int uiStartColumn = 0;
        if ( uiColumn > 0 ) uiStartColumn = uiColumn - 1;

        // Collect the sectors around the current one
        for ( unsigned int uiX = uiStartRow; uiX < uiStartRow + 3; uiX++ )
        {
            for ( unsigned int uiY = uiStartColumn; uiY < uiStartColumn + 3; uiY++ )
            {
                CClientStreamSector* pSector = Find ( uiX, uiY );
                if ( pSector )
                {
                    NewSectors.push_back ( pSector );
                }
            }
        }

        // Deactivate those that are not close anymore
        list < CClientStreamSector* > ::iterator iter = m_ActiveSectors.begin ();
        for ( ; iter != m_ActiveSectors.end (); iter++ )
        {
            bool bFound = false;
            list < CClientStreamSector* > ::iterator iterNew = NewSectors.begin ();
            for ( ; iterNew != NewSectors.end (); iterNew++ )
            {
                if ( *iter == *iterNew )
                {
                    bFound = true;
                    break;
                }
            }

            if ( !bFound )
            {
                (*iter)->Deactivate ();
            }
        }

        // Activate the new ones
        iter = NewSectors.begin ();
        for ( ; iter != NewSectors.end (); iter++ )
        {
            if ( !(*iter)->IsActivated () )
            {
                (*iter)->Activate ();
            }
        }

        m_ActiveSectors = NewSectors;
        m_uiCurrentRow = uiRow;
        m_uiCurrentColumn = uiColumn;
    }
}
