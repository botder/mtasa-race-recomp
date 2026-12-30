#ifndef __CClientCamera_H
#define __CClientCamera_H

class CClientManager;
class CClientPlayer;
class CClientPlayerManager;

class CClientCamera : public CClientEntity
{
public:
    CClientCamera ( CClientManager* pManager );
    ~CClientCamera ( void );

    int GetType ( void ) { return CCLIENTCAMERA; }
    void DoPulse ( void );

    void SetPosition ( const CVector& vecPosition ) {};
    void GetPosition ( CVector& vecPosition );
    void GetRotation ( CVector& vecRotation );
    float GetCameraRotation ( void );

    void SetView ( CVector* pvecSource, CVector* pvecFront );
    void GetView ( CVector& vecSource, CVector& vecFront );

    void SetFocus ( CVector* pvecTarget, bool bSmooth );
    void SetFocus ( CClientEntity* pEntity, int iMode, bool bSmooth );
    void SetFocus ( CClientPlayer* pPlayer, int iMode, bool bSmooth );
    void SetFocusToLocalPlayer ( void );

    void UnreferenceEntity ( CClientEntity* pEntity );
    void InvalidateEntity ( CClientEntity* pEntity );
    void RestoreEntity ( CClientEntity* pEntity );

    void AddYaw ( float fYaw );
    void AddPitch ( float fPitch );
    void Move ( void );
    void SetDistance ( float fDistance ) { m_fDistance = fDistance; }
    void SetSpeed ( float fSpeed ) { m_fSpeed = fSpeed; }

private:
    CClientManager* m_pManager;
    CClientPlayerManager* m_pPlayerManager;
    CClientPlayer* m_pFocusedPlayer;
    CClientEntity* m_pFocusedEntity;
    CEntity* m_pFocusedGameEntity;
    bool m_bInvalidated;
    float m_fDistance;
    bool m_bStreamable;
    bool m_bFixed;
    CVector m_vecDirection;
    bool m_bUnknown30;
    float m_fSpeed;
    float m_fYaw;
    float m_fPitch;
};

#endif
