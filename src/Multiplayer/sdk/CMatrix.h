/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        multiplayer_sa/sdk/CMatrix.h
*  PURPOSE:     Vector and matrix classes
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CMatrix_H
#define __CMatrix_H

#include <windows.h>

class CVector
{
public:
    FLOAT fX, fY, fZ;

    CVector ( void )
    {
        this->fX = 0;
        this->fY = 0;
        this->fZ = 0;
    };
};

class CMatrix
{
public:
    CVector vRoll;
    CVector vDirection;
    CVector vWas;
    CVector vPos;
};

#endif
