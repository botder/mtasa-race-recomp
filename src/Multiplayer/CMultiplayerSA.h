/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        multiplayer_sa/CMultiplayerSA.h
*  PURPOSE:     Multiplayer module class
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CMULTIPLAYERSA
#define __CMULTIPLAYERSA

#define HOOKPOS_FindPlayerCoors                                 0x56E010
#define HOOKPOS_FindPlayerCentreOfWorld                         0x56E250
#define HOOKPOS_FindPlayerHeading                               0x56E450
#define HOOKPOS_CStreaming_Update_Caller                        0x53BF09
#define HOOKPOS_CHud_Draw_Caller                                0x53E4FA
#define HOOKPOS_CRunningScript_Process                          0x469F00
#define HOOKPOS_CExplosion_AddExplosion                         0x736A50
#define HOOKPOS_CRealTimeShadowManager__ReturnRealTimeShadow    0x705B3B
#define HOOKPOS_CCustomRoadsignMgr__RenderRoadsignAtomic        0x6FF35B

#define FUNC_CStreaming_Update                                  0x40E670
#define FUNC_CAudioEngine__DisplayRadioStationName              0x507030
#define FUNC_CHud_Draw                                          0x58FAE0
#define FUNC_CPlayerInfoBase                                    0xB7CD98
#define FUNC_CMatrix__ConvertFromEulerAngles                    0x59AA40
#define FUNC_CMatrix__ConvertToEulerAngles                      0x59A840

class CMultiplayerSA : public CMultiplayer
{
public:
                                CMultiplayerSA              ( void );
    void                        InitHooks                   ( void );

    CRemoteData*                GetRemoteData               ( void ) { return RemoteData; };
    CPopulationMP*              GetPopulationMP             ( void ) { return Population; };
    void                        PreventLeavingVehicles      ( void );
    void                        HideRadar                   ( bool bHide );
    void                        Unknown10                   ( bool bUnknown );
    void                        SetCenterOfWorld            ( CEntity* entity, CVector* vecPosition, FLOAT fHeading );
    void                        DisablePadHandler           ( bool bDisabled );
    void                        DisableHeatHazeEffect       ( bool bDisable );
    void                        DisableAllVehicleWeapons    ( bool bDisable );
    void                        SetExplosionHandler         ( ExplosionHandler* pExplosionHandler );
    void                        AllowMouseMovement          ( bool bAllow );
    void                        DoSoundHacksOnLostFocus     ( bool bLostFocus );
    void                        DisableZoneNames            ( bool bDisabled );
    void                        DisableBirds                ( bool bDisabled );
    void                        SetSkyColor                 ( unsigned char TopRed, unsigned char TopGreen, unsigned char TopBlue, unsigned char BottomRed, unsigned char BottomGreen, unsigned char BottomBlue );
    void                        ResetSky                    ( void );
    void                        DisableClouds               ( bool bDisabled );
    void                        DisableEnterExitVehicleKey  ( bool bDisabled );
    void                        SetShotSyncDataForPed       ( CPed* pPed, CShotSyncData* pData );
    CShotSyncData*              GetLocalShotSyncData        ( void );
    void                        Reset                       ( void );
    void                        ConvertEulerAnglesToMatrix  ( CMatrix& Matrix, float fX, float fY, float fZ );
    void                        ConvertMatrixToEulerAngles  ( const CMatrix& Matrix, float& fX, float& fY, float& fZ );

private:
    CRemoteDataSA*              RemoteData;
    CPopulationSA*              Population;
};

#endif
