/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CCheckpointManager.h
*  PURPOSE:     Holds all checkpoints
*
*****************************************************************************/

#ifndef __CCHECKPOINTMANAGER_H
#define __CCHECKPOINTMANAGER_H

#include "CCheckpoint.h"
#include "sdk/xml/CXMLNode.h"

#include <list>

class CCheckpointManager
{
public:
                                        CCheckpointManager          ( void )                                        { m_ucNextID = 0; };
                                        ~CCheckpointManager         ( void )                                        { DeleteAll (); };

    CCheckpoint*                        Create                      ( void );
    bool                                Load                        ( CXMLNode* pNode );
    void                                Delete                      ( CCheckpoint* pCheckpoint );
    void                                DeleteAll                   ( void );

    CCheckpoint*                        GetNext                     ( CCheckpoint* pCheckpoint );
    CCheckpoint*                        GetFirst                    ( void );
    CCheckpoint*                        GetLast                     ( void );

    unsigned int                        Count                       ( void )                                        { return m_List.size (); };
    list < CCheckpoint* > ::iterator    IterBegin                   ( void )                                        { return m_List.begin (); };
    list < CCheckpoint* > ::iterator    IterEnd                     ( void )                                        { return m_List.end (); };

private:
    bool                                ReadPosition                ( CXMLNode* pNode, CCheckpoint* pCheckpoint );
    bool                                ReadType                    ( CXMLNode* pNode, CCheckpoint* pCheckpoint );
    bool                                ReadSize                    ( CXMLNode* pNode, CCheckpoint* pCheckpoint );
    bool                                ReadVehicle                 ( CXMLNode* pNode, CCheckpoint* pCheckpoint );
    bool                                ReadColor                   ( CXMLNode* pNode, CCheckpoint* pCheckpoint );

    list < CCheckpoint* >               m_List;
    unsigned char                       m_ucNextID;
};

#endif
