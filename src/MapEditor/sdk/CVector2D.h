#ifndef __CVector2D_H
#define __CVector2D_H

class CVector2D
{
public:
    CVector2D ( void )
    {
        fX = 0;
        fY = 0;
    }

    CVector2D ( float _fX, float _fY )
    {
        fX = _fX;
        fY = _fY;
    }

    float fX;
    float fY;
};

#endif
