#ifndef __CVector_H
#define __CVector_H

#include <windows.h>
#include <math.h>

class CVector
{
public:
    float fX, fY, fZ;

    CVector ( void )
    {
        fX = 0;
        fY = 0;
        fZ = 0;
    }

    CVector ( float _fX, float _fY, float _fZ )
    {
        fX = _fX;
        fY = _fY;
        fZ = _fZ;
    }

    void Normalize ( void )
    {
        double t = sqrt ( fX * fX + fY * fY + fZ * fZ );
        if ( t > 0 )
        {
            double fRcpt = 1 / t;
            fX *= fRcpt;
            fY *= fRcpt;
            fZ *= fRcpt;
        }
    }

    void operator+= ( CVector vecRight )
    {
        fX += vecRight.fX;
        fY += vecRight.fY;
        fZ += vecRight.fZ;
    }

    CVector operator+ ( CVector vecRight )
    {
        return CVector ( fX + vecRight.fX, fY + vecRight.fY, fZ + vecRight.fZ );
    }

    CVector operator* ( float fRight )
    {
        return CVector ( fX * fRight, fY * fRight, fZ * fRight );
    }

    CVector operator- ( CVector vecRight )
    {
        CVector vecResult ( fX - vecRight.fX, fY - vecRight.fY, fZ - vecRight.fZ );
        return vecResult;
    }
};

#endif
