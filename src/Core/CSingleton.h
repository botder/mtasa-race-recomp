/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CSingleton.h
*  PURPOSE:     Singleton base class, "Portions Copyright (C) Scott Bilas, 2000"
*
*****************************************************************************/

#ifndef __CSINGLETON_H
#define __CSINGLETON_H

#include <cassert>

template <typename T> class CSingleton
{
protected:
    static T* m_pSingleton;

public:
    CSingleton( void )
    {
        assert( !m_pSingleton );
        m_pSingleton = static_cast< T* > ( this );
    }

   ~CSingleton( void )
    {
        m_pSingleton = 0;
    }

    static T& GetSingleton( void )
    {
        assert ( m_pSingleton );
        return ( *m_pSingleton );
    }

    static T* GetSingletonPtr( void )
    {
        return m_pSingleton;
    }
};

#endif
