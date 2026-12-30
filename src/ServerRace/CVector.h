/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CVector.h
*  PURPOSE:     Vector and matrix structures
*
*****************************************************************************/

#ifndef __CVECTOR_H
#define __CVECTOR_H

struct CVector
{
    CVector ( void ) { fX = 0; fY = 0; fZ = 0; };
    CVector ( float _fX, float _fY, float _fZ ) { fX = _fX; fY = _fY; fZ = _fZ; };

    float fX, fY, fZ;
};

struct CMatrix
{
    CVector vRight;
    CVector vFront;
    CVector vUp;
    CVector vPos;
};

#endif
