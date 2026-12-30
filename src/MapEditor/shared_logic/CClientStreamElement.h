#ifndef __CClientStreamElement_H
#define __CClientStreamElement_H

class CClientStreamElement : public CClientEntity
{
    friend class CClientStreamSector;

public:
    CClientStreamElement ( void );
    ~CClientStreamElement ( void );

    virtual void Unknown14 ( void ) {};
    virtual bool IsStreamingLocked ( void ) { return m_bStreamingLocked; }
    virtual void SetStreamingLocked ( bool bLocked ) { m_bStreamingLocked = bLocked; }

    virtual void StreamIn ( void ) = 0;
    virtual void StreamOut ( void ) = 0;

    bool IsStreamedIn ( void ) { return m_bStreamedIn; }

protected:
    void UpdateStreamPosition ( const CVector& vecPosition );
    void SetStreamer ( CClientStreamSectorManager* pSectorManager );

    void NotifyCreate ( void )
    {
        if ( m_pSectorManager )
        {
            m_bStreamedIn = true;
            m_pSectorManager->AddStreamedIn ();
        }
    }

    void NotifyDestroy ( void )
    {
        if ( m_pSectorManager )
        {
            m_bStreamedIn = false;
            m_pSectorManager->RemoveStreamedIn ();
        }
    }

    CClientStreamSectorManager* m_pSectorManager;
    bool m_bStreamedIn;

public:
    bool m_bStreamable;

protected:
    bool m_bStreamingLocked;
    CClientStreamSector* m_pSector;
    float m_fWorldSize;
    float m_fSectorSize;
};

#endif
