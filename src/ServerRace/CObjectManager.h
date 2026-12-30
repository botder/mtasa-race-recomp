/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CObjectManager.h
*  PURPOSE:     Holds all map objects
*
*****************************************************************************/

#ifndef __COBJECTMANAGER_H
#define __COBJECTMANAGER_H

#include "CObject.h"
#include "sdk/xml/CXMLNode.h"

#include <list>

class CObjectManager
{
public:
                                        CObjectManager              ( void );
                                        ~CObjectManager             ( void );

    CObject*                            Create                      ( void );
    bool                                Create                      ( CXMLNode* pNode );
    void                                Delete                      ( CObject* pObject );
    void                                DeleteAll                   ( void );

    void                                Clear                       ( void );

    unsigned int                        Count                       ( void );

    list < CObject* > ::iterator        IterBegin                   ( void );
    list < CObject* > ::iterator        IterEnd                     ( void );

private:
    bool                                ReadPosition                ( CXMLNode* pNode, CObject* pObject );
    bool                                ReadRotation                ( CXMLNode* pNode, CObject* pObject );
    bool                                ReadModel                   ( CXMLNode* pNode, CObject* pObject );

    list < CObject* >                   m_List;
    unsigned short                      m_usNextID;
};

#endif
