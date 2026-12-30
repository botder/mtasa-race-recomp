/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/Forward.h
*  PURPOSE:	Functions of the interfaces passed on to a base class
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CGAMESA_FORWARD
#define __CGAMESA_FORWARD

// The interfaces are not inherited virtually, so that each class has to
// implement the functions of its own interface again

#define FORWARD_CEntity( BASE ) \
	VOID                SetPosition ( float fX, float fY, float fZ ) { BASE::SetPosition ( fX, fY, fZ ); } \
	VOID                SetPosition ( CVector * vecPosition ) { BASE::SetPosition ( vecPosition ); } \
	VOID                Teleport ( float fX, float fY, float fZ ) { BASE::Teleport ( fX, fY, fZ ); } \
	VOID                ProcessControl ( void ) { BASE::ProcessControl (  ); } \
	VOID                SetupLighting ( void ) { BASE::SetupLighting (  ); } \
	VOID                Render ( void ) { BASE::Render (  ); } \
	VOID                SetOrientation ( float fX, float fY, float fZ ) { BASE::SetOrientation ( fX, fY, fZ ); } \
	VOID                FixBoatOrientation ( void ) { BASE::FixBoatOrientation (  ); } \
	CVector *           GetPosition ( void ) { return BASE::GetPosition (  ); } \
	CMatrix *           GetMatrix ( CMatrix * matrix ) { return BASE::GetMatrix ( matrix ); } \
	void                SetRoll ( CVector *vecRoll ) { BASE::SetRoll ( vecRoll ); } \
	void                SetDirection ( CVector *vecDir ) { BASE::SetDirection ( vecDir ); } \
	void                SetWas ( CVector *vecWas ) { BASE::SetWas ( vecWas ); } \
	VOID                SetMatrix ( CMatrix * matrix ) { BASE::SetMatrix ( matrix ); } \
	WORD                GetModelIndex ( void ) { return BASE::GetModelIndex (  ); } \
	eEntityType         GetEntityType ( void ) { return BASE::GetEntityType (  ); } \
	FLOAT               GetDistanceFromCentreOfMassToBaseOfModel ( void ) { return BASE::GetDistanceFromCentreOfMassToBaseOfModel (  ); } \
	VOID                SetEntityStatus ( eEntityStatus bStatus ) { BASE::SetEntityStatus ( bStatus ); } \
	BYTE                GetEntityStatus ( void ) { return BASE::GetEntityStatus (  ); } \
	VOID                SetDoNotRemoveFromGameWhenDeleted ( bool bDoNotRemoveFromGame ) { BASE::SetDoNotRemoveFromGameWhenDeleted ( bDoNotRemoveFromGame ); } \
	VOID                SetUsesCollision ( BOOL bUsesCollision ) { BASE::SetUsesCollision ( bUsesCollision ); } \
	VOID                SetStatic ( BOOL bStatic ) { BASE::SetStatic ( bStatic ); } \
	VOID                SetAlpha ( DWORD dwAlpha ) { BASE::SetAlpha ( dwAlpha ); } \
	bool                IsOnScreen ( void ) { return BASE::IsOnScreen (  ); } \
	bool                IsVisible ( void ) { return BASE::IsVisible (  ); } \
	void                SetVisible ( bool bVisible ) { BASE::SetVisible ( bVisible ); } \
	VOID                MatrixConvertFromEulerAngles ( float fX, float fY, float fZ, int iUnknown ) { BASE::MatrixConvertFromEulerAngles ( fX, fY, fZ, iUnknown ); } \
	VOID                MatrixConvertToEulerAngles ( float * fX, float * fY, float * fZ, int iUnknown ) { BASE::MatrixConvertToEulerAngles ( fX, fY, fZ, iUnknown ); } \
	bool                IsPlayingAnimation ( char * szAnimName ) { return BASE::IsPlayingAnimation ( szAnimName ); }

#define FORWARD_CPhysical( BASE ) \
	CVector *           GetMoveSpeed ( CVector * vecMoveSpeed ) { return BASE::GetMoveSpeed ( vecMoveSpeed ); } \
	CVector *           GetTurnSpeed ( CVector * vecTurnSpeed ) { return BASE::GetTurnSpeed ( vecTurnSpeed ); } \
	VOID                SetMoveSpeed ( CVector * vecMoveSpeed ) { BASE::SetMoveSpeed ( vecMoveSpeed ); } \
	VOID                SetTurnSpeed ( CVector * vecTurnSpeed ) { BASE::SetTurnSpeed ( vecTurnSpeed ); } \
	VOID                ProcessCollision ( void ) { BASE::ProcessCollision (  ); }

#define FORWARD_CPed( BASE ) \
	VOID                AttachPedToBike ( CEntity * entity, CVector * vector, unsigned short sUnk, FLOAT fUnk, FLOAT fUnk2, eWeaponType weaponType ) { BASE::AttachPedToBike ( entity, vector, sUnk, fUnk, fUnk2, weaponType ); } \
	VOID                AttachPedToEntity ( CEntity * entity, CVector * vector, unsigned short sUnk, FLOAT fUnk, eWeaponType weaponType ) { BASE::AttachPedToEntity ( entity, vector, sUnk, fUnk, weaponType ); } \
	BOOL                CanSeeEntity ( CEntity * entity, FLOAT fDistance ) { return BASE::CanSeeEntity ( entity, fDistance ); } \
	CVehicle *          GetVehicle ( void ) { return BASE::GetVehicle (  ); } \
	VOID                Respawn ( CVector * position ) { BASE::Respawn ( position ); } \
	FLOAT               GetHealth ( void ) { return BASE::GetHealth (  ); } \
	void                SetHealth ( float fHealth ) { BASE::SetHealth ( fHealth ); } \
	VOID                SetIsStanding ( bool bStanding ) { BASE::SetIsStanding ( bStanding ); } \
	DWORD               GetType ( void ) { return BASE::GetType (  ); } \
	CPedIntelligence *  GetPedIntelligence ( void ) { return BASE::GetPedIntelligence (  ); } \
	DWORD *             GetMemoryValue ( DWORD dwOffset ) { return BASE::GetMemoryValue ( dwOffset ); } \
	CWeapon *           GiveWeapon ( eWeaponType weaponType, unsigned int uiAmmo ) { return BASE::GiveWeapon ( weaponType, uiAmmo ); } \
	CWeapon *           GetWeapon ( eWeaponSlot weaponSlot ) { return BASE::GetWeapon ( weaponSlot ); } \
	CWeapon *           GetWeapon ( eWeaponType weaponType ) { return BASE::GetWeapon ( weaponType ); } \
	FLOAT               GetCurrentRotation ( void ) { return BASE::GetCurrentRotation (  ); } \
	FLOAT               GetTargetRotation ( void ) { return BASE::GetTargetRotation (  ); } \
	VOID                SetCurrentRotation ( FLOAT fRotation ) { BASE::SetCurrentRotation ( fRotation ); } \
	VOID                SetTargetRotation ( FLOAT fRotation ) { BASE::SetTargetRotation ( fRotation ); } \
	eWeaponSlot         GetCurrentWeaponSlot ( void ) { return BASE::GetCurrentWeaponSlot (  ); } \
	void                SetCurrentWeaponSlot ( eWeaponSlot weaponSlot ) { BASE::SetCurrentWeaponSlot ( weaponSlot ); } \
	CVector *           GetBonePosition ( eBone bone, CVector * vecPosition ) { return BASE::GetBonePosition ( bone, vecPosition ); } \
	CVector *           GetTransformedBonePosition ( eBone bone, CVector * vecPosition ) { return BASE::GetTransformedBonePosition ( bone, vecPosition ); } \
	bool                IsDucking ( void ) { return BASE::IsDucking (  ); } \
	void                SetDucking ( bool bDuck ) { BASE::SetDucking ( bDuck ); } \
	void                SetCantBeKnockedOffBike ( int iCantBeKnockedOffBike ) { BASE::SetCantBeKnockedOffBike ( iCantBeKnockedOffBike ); }

#define FORWARD_CVehicle( BASE ) \
	bool                CanPedEnterCar ( void ) { return BASE::CanPedEnterCar (  ); } \
	bool                CanPedJumpOutCar ( CPed* pPed ) { return BASE::CanPedJumpOutCar ( pPed ); } \
	void                AddVehicleUpgrade ( DWORD dwModelID ) { BASE::AddVehicleUpgrade ( dwModelID ); } \
	bool                CanPedLeanOut ( CPed* pPed ) { return BASE::CanPedLeanOut ( pPed ); } \
	bool                CanPedStepOutCar ( bool bUnknown ) { return BASE::CanPedStepOutCar ( bUnknown ); } \
	bool                CarHasRoof ( void ) { return BASE::CarHasRoof (  ); } \
	void                ExtinguishCarFire ( void ) { BASE::ExtinguishCarFire (  ); } \
	DWORD               GetBaseVehicleType ( void ) { return BASE::GetBaseVehicleType (  ); } \
	void                SetBodyDirtLevel ( float fDirtLevel ) { BASE::SetBodyDirtLevel ( fDirtLevel ); } \
	float               GetBodyDirtLevel ( void ) { return BASE::GetBodyDirtLevel (  ); } \
	unsigned char       GetCurrentGear ( void ) { return BASE::GetCurrentGear (  ); } \
	float               GetGasPedal ( void ) { return BASE::GetGasPedal (  ); } \
	float               GetHeightAboveRoad ( void ) { return BASE::GetHeightAboveRoad (  ); } \
	float               GetSteerAngle ( void ) { return BASE::GetSteerAngle (  ); } \
	bool                GetTowBarPos ( CVector* pVector ) { return BASE::GetTowBarPos ( pVector ); } \
	bool                GetTowHitchPos ( CVector* pVector ) { return BASE::GetTowHitchPos ( pVector ); } \
	bool                IsOnItsSide ( void ) { return BASE::IsOnItsSide (  ); } \
	bool                IsLawEnforcementVehicle ( void ) { return BASE::IsLawEnforcementVehicle (  ); } \
	bool                IsPassenger ( CPed* pPed ) { return BASE::IsPassenger ( pPed ); } \
	bool                IsSphereTouchingVehicle ( CVector* vecOrigin, float fRadius ) { return BASE::IsSphereTouchingVehicle ( vecOrigin, fRadius ); } \
	bool                IsUpsideDown ( void ) { return BASE::IsUpsideDown (  ); } \
	void                MakeDirty ( CColPoint* pPoint ) { BASE::MakeDirty ( pPoint ); } \
	CPed*               GetDriver ( void ) { return BASE::GetDriver (  ); } \
	BOOL                IsBeingDriven ( void ) { return BASE::IsBeingDriven (  ); } \
	FLOAT               GetHealth ( void ) { return BASE::GetHealth (  ); } \
	VOID                SetHealth ( FLOAT fHealth ) { BASE::SetHealth ( fHealth ); } \
	bool                IsEngineBroken ( void ) { return BASE::IsEngineBroken (  ); } \
	void                SetEngineBroken ( bool bEngineBroken ) { BASE::SetEngineBroken ( bEngineBroken ); } \
	void                SetScriptLocked ( bool bLocked ) { BASE::SetScriptLocked ( bLocked ); } \
	VOID                PlaceBikeOnRoadProperly ( void ) { BASE::PlaceBikeOnRoadProperly (  ); } \
	VOID                PlaceAutomobileOnRoadProperly ( void ) { BASE::PlaceAutomobileOnRoadProperly (  ); } \
	VOID                SetColor ( char color1, char color2, char color3, char color4 ) { BASE::SetColor ( color1, color2, color3, color4 ); } \
	VOID                GetColor ( char * color1, char * color2, char * color3, char * color4 ) { BASE::GetColor ( color1, color2, color3, color4 ); } \
	VOID                GetTurretRotation ( float * fHorizontal, float * fVertical ) { BASE::GetTurretRotation ( fHorizontal, fVertical ); } \
	VOID                SetTurretRotation ( float fHorizontal, float fVertical ) { BASE::SetTurretRotation ( fHorizontal, fVertical ); } \
	BOOL                IsSirenOrAlarmActive ( void ) { return BASE::IsSirenOrAlarmActive (  ); } \
	VOID                SetSirenOrAlarmActive ( BOOL bActive ) { BASE::SetSirenOrAlarmActive ( bActive ); } \
	void                SetLandingGearDown ( bool bLandingGearDown ) { BASE::SetLandingGearDown ( bLandingGearDown ); } \
	float               GetLandingGearPosition ( void ) { return BASE::GetLandingGearPosition (  ); } \
	void                SetLandingGearPosition ( float fPosition ) { BASE::SetLandingGearPosition ( fPosition ); } \
	bool                IsLandingGearDown ( void ) { return BASE::IsLandingGearDown (  ); } \
	void                Fix ( void ) { BASE::Fix (  ); } \
	DWORD *             GetMemoryValue ( DWORD dwOffset ) { return BASE::GetMemoryValue ( dwOffset ); } \
	void                BlowUp ( CEntity* pCreator ) { BASE::BlowUp ( pCreator ); } \
	CDamageManager *    GetDamageManager ( void ) { return BASE::GetDamageManager (  ); } \
	VOID                FadeOut ( bool bFadeOut ) { BASE::FadeOut ( bFadeOut ); } \
	bool                IsFadingOut ( void ) { return BASE::IsFadingOut (  ); } \
	bool                IsDamaged ( void ) { return BASE::IsDamaged (  ); } \
	bool                IsDrowning ( void ) { return BASE::IsDrowning (  ); } \
	bool                IsEngineOn ( void ) { return BASE::IsEngineOn (  ); } \
	bool                IsHandbrakeOn ( void ) { return BASE::IsHandbrakeOn (  ); } \
	bool                IsRCVehicle ( void ) { return BASE::IsRCVehicle (  ); } \
	bool                GetAlwaysLeaveSkidMarks ( void ) { return BASE::GetAlwaysLeaveSkidMarks (  ); } \
	bool                GetCanBeDamaged ( void ) { return BASE::GetCanBeDamaged (  ); } \
	bool                GetCanBeTargettedByHeatSeekingMissiles ( void ) { return BASE::GetCanBeTargettedByHeatSeekingMissiles (  ); } \
	bool                GetCanShootPetrolTank ( void ) { return BASE::GetCanShootPetrolTank (  ); } \
	bool                GetComedyControls ( void ) { return BASE::GetComedyControls (  ); } \
	bool                GetGunSwitchedOff ( void ) { return BASE::GetGunSwitchedOff (  ); } \
	bool                GetLightsOn ( void ) { return BASE::GetLightsOn (  ); } \
	bool                GetTakeLessDamage ( void ) { return BASE::GetTakeLessDamage (  ); } \
	bool                GetTyresDontBurst ( void ) { return BASE::GetTyresDontBurst (  ); } \
	unsigned short      GetAdjustablePropertyValue ( void ) { return BASE::GetAdjustablePropertyValue (  ); } \
	float               GetHelicopterRotorSpeed ( void ) { return BASE::GetHelicopterRotorSpeed (  ); } \
	void                SetAlwaysLeaveSkidMarks ( bool bAlwaysLeaveSkidMarks ) { BASE::SetAlwaysLeaveSkidMarks ( bAlwaysLeaveSkidMarks ); } \
	void                SetCanBeDamaged ( bool bCanBeDamaged ) { BASE::SetCanBeDamaged ( bCanBeDamaged ); } \
	void                SetCanBeTargettedByHeatSeekingMissiles ( bool bEnabled ) { BASE::SetCanBeTargettedByHeatSeekingMissiles ( bEnabled ); } \
	void                SetCanShootPetrolTank ( bool bCanShoot ) { BASE::SetCanShootPetrolTank ( bCanShoot ); } \
	void                SetComedyControls ( bool bComedyControls ) { BASE::SetComedyControls ( bComedyControls ); } \
	void                SetEngineOn ( bool bEngineOn ) { BASE::SetEngineOn ( bEngineOn ); } \
	void                SetGunSwitchedOff ( bool bGunsOff ) { BASE::SetGunSwitchedOff ( bGunsOff ); } \
	void                SetHandbrakeOn ( bool bHandbrakeOn ) { BASE::SetHandbrakeOn ( bHandbrakeOn ); } \
	void                SetLightsOn ( bool bLightsOn ) { BASE::SetLightsOn ( bLightsOn ); } \
	void                SetTakeLessDamage ( bool bTakeLessDamage ) { BASE::SetTakeLessDamage ( bTakeLessDamage ); } \
	void                SetTyresDontBurst ( bool bTyresDontBurst ) { BASE::SetTyresDontBurst ( bTyresDontBurst ); } \
	void                SetAdjustablePropertyValue ( unsigned short usAdjustableProperty ) { BASE::SetAdjustablePropertyValue ( usAdjustableProperty ); } \
	void                SetHelicopterRotorSpeed ( float fSpeed ) { BASE::SetHelicopterRotorSpeed ( fSpeed ); } \
	unsigned char       GetNumberGettingIn ( void ) { return BASE::GetNumberGettingIn (  ); } \
	unsigned char       GetPassengerCount ( void ) { return BASE::GetPassengerCount (  ); } \
	unsigned char       GetMaxPassengerCount ( void ) { return BASE::GetMaxPassengerCount (  ); }

#define FORWARD_CAutomobile( BASE ) \
	bool                BurstTyre ( DWORD dwTyreID ) { return BASE::BurstTyre ( dwTyreID ); } \
	bool                BreakTowLink ( void ) { return BASE::BreakTowLink (  ); } \
	void                BlowUpCar ( CEntity* pEntity ) { BASE::BlowUpCar ( pEntity ); } \
	void                BlowUpCarsInPath ( void ) { BASE::BlowUpCarsInPath (  ); } \
	void                CloseAllDoors ( void ) { BASE::CloseAllDoors (  ); } \
	void                CloseBoot ( void ) { BASE::CloseBoot (  ); } \
	float               FindWheelWidth ( bool bUnknown ) { return BASE::FindWheelWidth ( bUnknown ); } \
	void                FixDoor ( int iCarNodeIndex, eDoorsSA Door ) { BASE::FixDoor ( iCarNodeIndex, Door ); } \
	int                 FixPanel ( int iCarNodeIndex, ePanelsSA Panel ) { return BASE::FixPanel ( iCarNodeIndex, Panel ); } \
	bool                GetAllWheelsOffGround ( void ) { return BASE::GetAllWheelsOffGround (  ); } \
	float               GetCarPitch ( void ) { return BASE::GetCarPitch (  ); } \
	float               GetCarRoll ( void ) { return BASE::GetCarRoll (  ); } \
	void                GetComponentWorldPosition ( int iComponentID, CVector* pVector ) { BASE::GetComponentWorldPosition ( iComponentID, pVector ); } \
	DWORD               GetNumContactWheels ( void ) { return BASE::GetNumContactWheels (  ); } \
	float               GetRearHeightAboveRoad ( void ) { return BASE::GetRearHeightAboveRoad (  ); } \
	bool                IsComponentPresent ( int iComponentID ) { return BASE::IsComponentPresent ( iComponentID ); } \
	bool                IsDoorClosed ( eDoorsSA Door ) { return BASE::IsDoorClosed ( Door ); } \
	bool                IsDoorFullyOpen ( eDoorsSA Door ) { return BASE::IsDoorFullyOpen ( Door ); } \
	bool                IsDoorMissing ( eDoorsSA Door ) { return BASE::IsDoorMissing ( Door ); } \
	bool                IsDoorReady ( eDoorsSA Door ) { return BASE::IsDoorReady ( Door ); } \
	bool                IsInAir ( void ) { return BASE::IsInAir (  ); } \
	bool                IsOpenTopCar ( void ) { return BASE::IsOpenTopCar (  ); } \
	void                PlayCarHorn ( void ) { BASE::PlayCarHorn (  ); } \
	void                PopBoot ( void ) { BASE::PopBoot (  ); } \
	void                PopBootUsingPhysics ( void ) { BASE::PopBootUsingPhysics (  ); } \
	void                PopDoor ( int iCarNodeIndex, eDoorsSA Door, bool bUnknown ) { BASE::PopDoor ( iCarNodeIndex, Door, bUnknown ); } \
	void                PopPanel ( int iCarNodeIndex, ePanelsSA Panel, bool bFallOffFast ) { BASE::PopPanel ( iCarNodeIndex, Panel, bFallOffFast ); } \
	void                ResetSuspension ( void ) { BASE::ResetSuspension (  ); } \
	void                SetRandomDamage ( bool bUnknown ) { BASE::SetRandomDamage ( bUnknown ); } \
	void                SetTaxiLight ( bool bState ) { BASE::SetTaxiLight ( bState ); } \
	void                SetTotalDamage ( bool bUnknown ) { BASE::SetTotalDamage ( bUnknown ); } \
	void                SetTowLink ( CVehicle* pVehicle, bool bRemoveAdd ) { BASE::SetTowLink ( pVehicle, bRemoveAdd ); } \
	CPhysical*          SpawnFlyingComponent ( int iCarNodeIndex, int iUnknown ) { return BASE::SpawnFlyingComponent ( iCarNodeIndex, iUnknown ); }

#endif
