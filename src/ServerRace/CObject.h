/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CObject.h
*  PURPOSE:     Map object
*
*****************************************************************************/

#ifndef __COBJECT_H
#define __COBJECT_H

#include "CVector.h"

class CObject
{
public:
                            CObject                     ( void );
                            ~CObject                    ( void );

    unsigned short          GetID                       ( void );
    void                    SetID                       ( unsigned short usID );

    unsigned short          GetModel                    ( void );
    void                    SetModel                    ( unsigned short usModel );

    const CVector&          GetPosition                 ( void );
    void                    SetPosition                 ( const CVector& vecPosition );

    const CVector&          GetRotation                 ( void );
    void                    SetRotation                 ( const CVector& vecRotation );

    static bool             IsValidModel                ( unsigned int uiModel );

private:
    unsigned short          m_usID;
    unsigned short          m_usModel;
    CVector                 m_vecPosition;
    CVector                 m_vecRotation;
};

#endif
