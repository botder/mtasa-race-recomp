/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CCheckpoint.h
*  PURPOSE:     Checkpoint
*
*****************************************************************************/

#ifndef __CCHECKPOINT_H
#define __CCHECKPOINT_H

#include "CVector.h"

class CCheckpoint
{
public:
                            CCheckpoint                 ( void );
                            ~CCheckpoint                ( void );

    unsigned char           GetID                       ( void );
    void                    SetID                       ( unsigned char ucID );

    unsigned char           GetType                     ( void );
    void                    SetType                     ( unsigned char ucType );

    void                    GetPosition                 ( CVector& vecPosition );
    void                    SetPosition                 ( const CVector& vecPosition );

    float                   GetSize                     ( void );
    void                    SetSize                     ( float fSize );

    unsigned short          GetVehicle                  ( void );
    void                    SetVehicle                  ( unsigned short usVehicle );

    unsigned char           GetRed                      ( void );
    unsigned char           GetGreen                    ( void );
    unsigned char           GetBlue                     ( void );
    void                    SetColor                    ( unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue );

private:
    unsigned char           m_ucID;
    unsigned char           m_ucType;
    CVector                 m_vecPosition;
    float                   m_fSize;
    unsigned short          m_usVehicle;
    unsigned char           m_ucRed;
    unsigned char           m_ucGreen;
    unsigned char           m_ucBlue;
};

#endif
