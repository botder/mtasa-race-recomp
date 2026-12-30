#ifndef __CSlotArray_H
#define __CSlotArray_H

// Fixed number of slots for game objects of which the game has a limited amount
template < class T >
class CSlotArray
{
public:
    CSlotArray ( int iCount, bool bDelete )
    {
        m_iCount = iCount;
        m_bDelete = bDelete;
        m_ppSlots = new T* [ iCount ];
        for ( int i = 0; i < m_iCount; i++ )
        {
            m_ppSlots [ i ] = NULL;
        }
    }

    ~CSlotArray ( void )
    {
        RemoveAll ( m_bDelete );
        delete [] m_ppSlots;
    }

    int FindFreeSlot ( void )
    {
        for ( int i = 0; i < m_iCount; i++ )
        {
            if ( !m_ppSlots [ i ] )
            {
                return i;
            }
        }

        return -1;
    }

    bool IsValid ( int iSlot )
    {
        return iSlot >= 0 && iSlot < m_iCount;
    }

    void Set ( int iSlot, T* pItem )
    {
        if ( IsValid ( iSlot ) )
        {
            m_ppSlots [ iSlot ] = pItem;
        }
    }

    void Remove ( int iSlot, bool bDelete )
    {
        if ( iSlot >= 0 && iSlot < m_iCount )
        {
            if ( m_ppSlots [ iSlot ] )
            {
                if ( bDelete )
                {
                    delete m_ppSlots [ iSlot ];
                }

                m_ppSlots [ iSlot ] = NULL;
            }
        }
    }

    void Remove ( T* pItem, bool bDelete )
    {
        if ( pItem )
        {
            for ( int i = 0; i < m_iCount; i++ )
            {
                if ( m_ppSlots [ i ] == pItem )
                {
                    Remove ( i, bDelete );
                }
            }
        }
    }

    void RemoveAll ( bool bDelete )
    {
        for ( int i = 0; i < m_iCount; i++ )
        {
            Remove ( i, bDelete );
        }
    }

private:
    int m_iCount;
    bool m_bDelete;
    T** m_ppSlots;
};

#endif
