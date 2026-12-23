// Part two of the Unreal API model: pawns, characters, controllers, game framework, input, camera,
// animation, UI, AI, networking, abilities, effects and sound. Declarations only. Not the real engine.
#pragma once

// ---------- input ----------
struct FKey { FKey() {} FKey(const char* N); FName GetFName() const; FText GetDisplayName(bool bLong = true) const; bool IsGamepadKey() const; bool IsMouseButton() const; bool operator==(const FKey& o) const; };
struct EKeys { static const FKey LeftMouseButton, RightMouseButton, SpaceBar, LeftShift, E, F, R, Q, W, A, S, D, Escape, Tab, I, P, One, Two, Three, Gamepad_FaceButton_Bottom, Gamepad_FaceButton_Right, Gamepad_LeftThumbstick, Gamepad_Special_Right, Enter; };
enum EInputEvent { IE_Pressed, IE_Released, IE_Repeat, IE_DoubleClick, IE_Axis };
class UInputComponent : public UActorComponent {
public:
    template <typename U> void BindAction(FName N, EInputEvent E, U* o, void (U::*f)());
    template <typename U> void BindAxis(FName N, U* o, void (U::*f)(float));
};
class UInputAction : public UObject { public: bool bConsumeInput = true; };
class UInputMappingContext : public UObject { public: void MapKey(const UInputAction* A, FKey K); void UnmapKey(const UInputAction* A, FKey K); };
class UInputModifier : public UObject {};
class UInputTrigger : public UObject {};
enum class EInputActionValueType : uint8 { Boolean, Axis1D, Axis2D, Axis3D };
struct FInputActionValue {
    FInputActionValue() {} FInputActionValue(bool b); FInputActionValue(float f); FInputActionValue(const FVector2D& v);
    template <typename T> T Get() const;
    float GetMagnitude() const; EInputActionValueType GetValueType() const;
};
template <> bool FInputActionValue::Get<bool>() const; template <> float FInputActionValue::Get<float>() const; template <> FVector2D FInputActionValue::Get<FVector2D>() const; template <> FVector FInputActionValue::Get<FVector>() const;
enum class ETriggerEvent : uint8 { None, Triggered, Started, Ongoing, Canceled, Completed };
struct FInputActionInstance { FInputActionValue GetValue() const; float GetElapsedTime() const; float GetTriggeredTime() const; ETriggerEvent GetTriggerEvent() const; };
struct FEnhancedInputActionEventBinding { uint32 GetHandle() const; };
class UEnhancedInputComponent : public UInputComponent {
public:
    template <typename U, typename C, typename = std::enable_if_t<std::is_base_of_v<C, U>>> FEnhancedInputActionEventBinding& BindAction(const UInputAction* A, ETriggerEvent E, U* o, void (C::*f)(const FInputActionValue&));
    template <typename U, typename C, typename = std::enable_if_t<std::is_base_of_v<C, U>>> FEnhancedInputActionEventBinding& BindAction(const UInputAction* A, ETriggerEvent E, U* o, void (C::*f)());
    template <typename U, typename C, typename = std::enable_if_t<std::is_base_of_v<C, U>>> FEnhancedInputActionEventBinding& BindAction(const UInputAction* A, ETriggerEvent E, U* o, void (C::*f)(const FInputActionInstance&));
    template <typename U> FEnhancedInputActionEventBinding& BindAction(const UInputAction* A, ETriggerEvent E, U* o, FName FunctionName);
    bool RemoveBindingByHandle(uint32 H); void ClearActionBindings();
};
struct FModifyContextOptions { bool bIgnoreAllPressedKeysUntilRelease = true; };
class UEnhancedInputLocalPlayerSubsystem : public UObject {
public:
    void AddMappingContext(const UInputMappingContext* C, int32 Priority, const FModifyContextOptions& O = FModifyContextOptions());
    void RemoveMappingContext(const UInputMappingContext* C, const FModifyContextOptions& O = FModifyContextOptions());
    void ClearAllMappings(); bool HasMappingContext(const UInputMappingContext* C) const;
    class UEnhancedInputUserSettings* GetUserSettings() const;
};
enum class EPlayerMappableKeySlot : uint8 { First, Second, Third, Fourth, Fifth, Sixth, Seventh, Unspecified };
struct FMapPlayerKeyArgs { FName MappingName; EPlayerMappableKeySlot Slot = EPlayerMappableKeySlot::First; FKey NewKey; FString ProfileIdString; bool bCreateMatchingSlotIfNeeded = true; bool bDeferOnSettingsChangedBroadcast = false; };
struct FGameplayTagContainer;
class UEnhancedInputUserSettings : public UObject { public: void ApplySettings(); void SaveSettings(); void AsyncSaveSettings(); void MapPlayerKey(const FMapPlayerKeyArgs& Args, FGameplayTagContainer& FailureReason); void UnMapPlayerKey(const FMapPlayerKeyArgs& Args, FGameplayTagContainer& FailureReason); void ResetAllPlayerKeysInRow(const FMapPlayerKeyArgs& Args, FGameplayTagContainer& FailureReason); };

// ---------- pawns, controllers and characters ----------
class UPawnMovementComponent;
enum class EAutoPossessAI : uint8 { Disabled, PlacedInWorld, Spawned, PlacedInWorldOrSpawned };
class APawn : public AActor {
public:
    bool bUseControllerRotationPitch = false, bUseControllerRotationYaw = false, bUseControllerRotationRoll = false;
    TSubclassOf<AController> AIControllerClass; EAutoPossessAI AutoPossessAI = EAutoPossessAI::PlacedInWorld; int AutoPossessPlayer = 0;
    virtual void SetupPlayerInputComponent(UInputComponent* Input); virtual void PossessedBy(AController* C); virtual void UnPossessed(); virtual void OnRep_PlayerState(); virtual void OnRep_Controller(); virtual void NotifyControllerChanged(); virtual void PawnClientRestart(); virtual void Restart();
    AController* GetController() const; template <typename T> T* GetController() const; APlayerState* GetPlayerState() const; template <typename T> T* GetPlayerState() const;
    bool IsLocallyControlled() const; bool IsPlayerControlled() const; virtual void DetachFromControllerPendingDestroy(); bool IsBotControlled() const;
    FRotator GetControlRotation() const; FRotator GetBaseAimRotation() const; virtual FVector GetPawnViewLocation() const;
    void AddMovementInput(FVector Dir, float Scale = 1.f, bool bForce = false); void AddControllerYawInput(float V); void AddControllerPitchInput(float V); void AddControllerRollInput(float V);
    virtual UPawnMovementComponent* GetMovementComponent() const; FVector GetLastMovementInputVector() const; FVector GetPendingMovementInputVector() const; void SpawnDefaultController();
    float BaseEyeHeight = 64; APlayerController* GetLocalViewingPlayerController() const;
    TObjectPtr<AController> Controller;
};
class UMovementComponent : public UActorComponent { public: FVector Velocity; float GetMaxSpeed() const; void StopMovementImmediately(); bool bConstrainToPlane = false; USceneComponent* UpdatedComponent = nullptr; void SetUpdatedComponent(USceneComponent* C); };
struct FNavAgentProperties { bool bCanCrouch = false; bool bCanJump = true; bool bCanWalk = true; bool bCanSwim = true; bool bCanFly = false; float AgentRadius = 0, AgentHeight = 0; };
class UNavMovementComponent : public UMovementComponent { public: FNavAgentProperties NavAgentProps; FNavAgentProperties& GetNavAgentPropertiesRef() { return NavAgentProps; } };
class UPawnMovementComponent : public UNavMovementComponent { public: bool IsFalling() const; bool IsMovingOnGround() const; bool IsCrouching() const; bool IsFlying() const; bool IsSwimming() const; };
class UFloatingPawnMovement : public UPawnMovementComponent { public: float MaxSpeed = 1200, Acceleration = 4000, Deceleration = 8000, TurningBoost = 8; };
enum EMovementMode { MOVE_None, MOVE_Walking, MOVE_NavWalking, MOVE_Falling, MOVE_Swimming, MOVE_Flying, MOVE_Custom };
struct FFindFloorResult { bool bBlockingHit = false; bool bWalkableFloor = false; FHitResult HitResult; float FloorDist = 0; bool IsWalkableFloor() const; };
class UCharacterMovementComponent : public UPawnMovementComponent {
public:
    float MaxWalkSpeed = 600, MaxWalkSpeedCrouched = 300, MaxAcceleration = 2048, BrakingDecelerationWalking = 2048, BrakingDecelerationFalling = 0, BrakingFrictionFactor = 2, GroundFriction = 8, JumpZVelocity = 420, AirControl = 0.05f, GravityScale = 1, MaxStepHeight = 45, MaxFlySpeed = 600, MaxSwimSpeed = 300, MaxCustomMovementSpeed = 600, Mass = 100, BrakingFriction = 0, CrouchedHalfHeight = 40, FallingLateralFriction = 0;
    FRotator RotationRate; bool bOrientRotationToMovement = false; bool bUseControllerDesiredRotation = false; bool bUseSeparateBrakingFriction = false; bool bCanWalkOffLedgesWhenCrouching = false; bool bRequestedMoveUseAcceleration = true; bool bWantsToCrouch = false; bool bIgnoreBaseRotation = false; bool bUseRVOAvoidance = false; float AvoidanceConsiderationRadius = 500; void SetAvoidanceEnabled(bool b);
    EMovementMode MovementMode = MOVE_Walking; uint8 CustomMovementMode = 0;
    void SetMovementMode(EMovementMode M, uint8 Custom = 0); void SetWalkableFloorAngle(float A); float GetWalkableFloorAngle() const; FVector GetCurrentAcceleration() const; float GetMaxSpeed() const;
    void AddImpulse(FVector I, bool bVelChange = false); void Launch_Dummy(); bool IsWalking() const; FFindFloorResult CurrentFloor; float GetGravityZ() const; void DisableMovement(); void SetJumpAllowed(bool b);
    virtual void PhysCustom(float dt, int32 Iterations); virtual void OnMovementModeChanged(EMovementMode Prev, uint8 PrevCustom);
    virtual float GetMaxSpeed_Dummy() const;
};
template <typename E> struct TEnumAsByte { E V; TEnumAsByte() {} TEnumAsByte(E e) : V(e) {} operator E() const { return V; } };
class USkeletalMeshComponent;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLandedSignature, const FHitResult&, Hit);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FMovementModeChangedSignature, class ACharacter*, Character, EMovementMode, PrevMovementMode, uint8, PreviousCustomMode);
class ACharacter : public APawn {
public:
    ACharacter();
    UCapsuleComponent* GetCapsuleComponent() const; USkeletalMeshComponent* GetMesh() const; UCharacterMovementComponent* GetCharacterMovement() const; virtual UPawnMovementComponent* GetMovementComponent() const override;
    virtual void Jump(); virtual void StopJumping(); bool CanJump() const; virtual void Landed(const FHitResult& Hit); virtual void OnJumped_Implementation(); int32 JumpMaxCount = 1; float JumpMaxHoldTime = 0; bool bPressedJump = false;
    virtual void Crouch(bool bClientSimulation = false); virtual void UnCrouch(bool bClientSimulation = false); bool CanCrouch() const; bool bIsCrouched = false; virtual void OnStartCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust); virtual void OnEndCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust);
    void LaunchCharacter(FVector V, bool bXYOverride, bool bZOverride);
    float PlayAnimMontage(UAnimMontage* M, float Rate = 1.f, FName Section = NAME_None); void StopAnimMontage(UAnimMontage* M = nullptr); UAnimMontage* GetCurrentMontage() const;
    FLandedSignature LandedDelegate; FMovementModeChangedSignature MovementModeChangedDelegate; virtual void OnMovementModeChanged(EMovementMode PrevMode, uint8 PrevCustom = 0);
    virtual void FaceRotation(FRotator R, float DeltaTime = 0.f);
};
struct FViewTargetTransitionParams { float BlendTime = 0; };
class APlayerCameraManager : public AActor { public: float ViewPitchMin = -89, ViewPitchMax = 89; FVector GetCameraLocation() const; FRotator GetCameraRotation() const; void StartCameraShake(TSubclassOf<class UCameraShakeBase> S, float Scale = 1.f); void StartCameraFade(float From, float To, float Dur, FLinearColor C, bool bAudio = false, bool bHold = false); float GetFOVAngle() const; };
class UCameraShakeBase : public UObject {};
struct FInputModeGameOnly { }; struct FInputModeUIOnly { void SetWidgetToFocus(TSharedPtr<class SWidget> W); void SetLockMouseToViewportBehavior(int B); };
struct FInputModeGameAndUI { void SetWidgetToFocus(TSharedPtr<class SWidget> W); void SetHideCursorDuringCapture(bool b); void SetLockMouseToViewportBehavior(int B); };
class SWidget {};
class AController : public AActor {
public:
    APawn* GetPawn() const; template <typename T> T* GetPawn() const; virtual void Possess(APawn* P); virtual void UnPossess(); virtual void OnPossess(APawn* P); virtual void OnUnPossess();
    FRotator GetControlRotation() const; virtual void SetControlRotation(const FRotator& R); APlayerState* PlayerState = nullptr; template <typename T> T* GetPlayerState() const;
    bool IsLocalController() const; bool IsLocalPlayerController() const; bool IsPlayerController() const; bool LineOfSightTo(const AActor* O, FVector ViewPoint = FVector(), bool bAlternate = false) const;
    void SetIgnoreMoveInput(bool b); void SetIgnoreLookInput(bool b); void ResetIgnoreInputFlags(); virtual void GetPlayerViewPoint(FVector& L, FRotator& R) const; APawn* GetPawnOrSpectator_Dummy() const;
    virtual void StopMovement();
};
enum EViewTargetBlendFunction { VTBlend_Linear, VTBlend_Cubic, VTBlend_EaseIn, VTBlend_EaseOut, VTBlend_PreBlended, VTBlend_MAX };
class APlayerController : public AController {
public:
    TObjectPtr<APlayerCameraManager> PlayerCameraManager; bool bShowMouseCursor = false; bool bEnableClickEvents = false; bool bEnableMouseOverEvents = false; class ULocalPlayer* GetLocalPlayer() const; TObjectPtr<UPlayer> Player;
    virtual void SetupInputComponent(); virtual void PlayerTick(float dt); virtual void BeginPlayingState(); virtual void OnRep_Pawn(); virtual void AcknowledgePossession(APawn* P); virtual void ReceivedPlayer();
    void SetInputMode(const FInputModeGameOnly& M); void SetInputMode(const FInputModeUIOnly& M); void SetInputMode(const FInputModeGameAndUI& M);
    void SetPause(bool b); bool IsPaused() const; void ClientTravel(const FString& URL, int TravelType, bool bSeamless = false); void ConsoleCommand(const FString& C, bool bWriteToLog = true);
    bool GetHitResultUnderCursor(ECollisionChannel C, bool bComplex, FHitResult& Out) const; bool DeprojectMousePositionToWorld(FVector& L, FVector& D) const; bool ProjectWorldLocationToScreen(FVector W, FVector2D& S, bool bRelative = false) const; bool GetMousePosition(float& X, float& Y) const; void GetViewportSize(int32& X, int32& Y) const;
    void SetCinematicMode(bool bInCinematicMode, bool bHidePlayer, bool bAffectsHUD, bool bAffectsMovement, bool bAffectsTurning); void SetViewTargetWithBlend(AActor* T, float Blend = 0, EViewTargetBlendFunction Func = VTBlend_Linear, float Exp = 0, bool bLock = false); void ClientStartCameraShake(TSubclassOf<UCameraShakeBase> S, float Scale = 1.f); AHUD* GetHUD() const; template <typename T> T* GetHUD() const;
    void FlushPressedKeys(); bool IsInputKeyDown(FKey K) const; bool WasInputKeyJustPressed(FKey K) const; void PlayDynamicForceFeedback(float Intensity, float Duration, bool L1, bool L2, bool R1, bool R2);
    virtual void ClientRestart(APawn* P); virtual void ServerRestartPlayer(); void ClientReturnToMainMenuWithTextReason(const FText& R);
};
class APlayerState : public AInfo { public: float GetScore() const; void SetScore(float S); FString GetPlayerName() const; virtual void SetPlayerName(const FString& N); int32 GetPlayerId() const; APawn* GetPawn() const; template <typename T> T* GetPawn() const; APlayerController* GetPlayerController() const; bool IsABot() const; virtual void CopyProperties(APlayerState* PS); float GetPingInMilliseconds() const; };
class AGameStateBase : public AInfo { public: TArray<TObjectPtr<APlayerState>> PlayerArray; float GetServerWorldTimeSeconds() const; bool HasBegunPlay() const; AGameModeBase* AuthorityGameMode = nullptr; virtual void AddPlayerState(APlayerState* P); virtual void RemovePlayerState(APlayerState* P); };
class AGameState : public AGameStateBase { public: FName GetMatchState() const; bool IsMatchInProgress() const; };
class AGameSession : public AInfo { public: int32 MaxPlayers = 16; };
class AGameModeBase : public AInfo {
public:
    TSubclassOf<APawn> DefaultPawnClass; TSubclassOf<APlayerController> PlayerControllerClass; TSubclassOf<APlayerState> PlayerStateClass; TSubclassOf<AGameStateBase> GameStateClass; TSubclassOf<AHUD> HUDClass; TSubclassOf<class ASpectatorPawn> SpectatorClass; bool bUseSeamlessTravel = false; bool bStartPlayersAsSpectators = false; TObjectPtr<AGameSession> GameSession;
    virtual void InitGame(const FString& Map, const FString& Options, FString& Error); virtual void PreLogin(const FString& Options, const FString& Address, const struct FUniqueNetIdRepl& Id, FString& Error); virtual void PostLogin(APlayerController* PC); virtual void Logout(AController* Exiting); virtual void HandleStartingNewPlayer(APlayerController* PC);
    virtual void RestartPlayer(AController* C); virtual void RestartPlayerAtPlayerStart(AController* C, AActor* Start); virtual void RestartPlayerAtTransform(AController* C, const FTransform& T); virtual AActor* ChoosePlayerStart(AController* C); virtual AActor* FindPlayerStart(AController* C, const FString& Tag = FString()); virtual bool ShouldSpawnAtStartSpot(AController* C);
    virtual UClass* GetDefaultPawnClassForController(AController* C); virtual APawn* SpawnDefaultPawnFor(AController* C, AActor* Start); virtual void StartPlay(); virtual bool ReadyToStartMatch(); virtual void ResetLevel(); virtual bool AllowCheats(APlayerController* P);
    int32 GetNumPlayers(); AGameStateBase* GetGameState_Dummy() const; template <typename T> T* GetGameState() const; TObjectPtr<AGameStateBase> GameState;
    virtual FString InitNewPlayer(APlayerController* PC, const struct FUniqueNetIdRepl& Id, const FString& Options, const FString& Portal = TEXT(""));
    virtual void GenericPlayerInitialization(AController* C); virtual void SwapPlayerControllers(APlayerController* Old, APlayerController* New);
};
class AGameMode : public AGameModeBase { public: virtual void HandleMatchHasStarted(); virtual void HandleMatchHasEnded(); virtual void EndMatch(); virtual void StartMatch(); FName GetMatchState() const; int32 NumPlayers = 0; bool bDelayedStart = false; virtual bool ReadyToEndMatch(); };
struct FUniqueNetIdRepl { bool IsValid() const; FString ToString() const; };
class ASpectatorPawn : public APawn {};
class ADefaultPawn : public APawn {};
class AHUD : public AActor { public: virtual void DrawHUD(); class UCanvas* Canvas = nullptr; void DrawText(const FString& T, FLinearColor C, float X, float Y, class UFont* F = nullptr, float Scale = 1.f, bool bScalePos = false); void DrawRect(FLinearColor C, float X, float Y, float W, float H); void DrawLine(float X1, float Y1, float X2, float Y2, FLinearColor C, float Thick = 0); APlayerController* GetOwningPlayerController() const; APawn* GetOwningPawn() const; };
class UCanvas : public UObject { public: float ClipX = 0, ClipY = 0; };
class UFont : public UObject {};

// ---------- camera ----------
struct FWeightedBlendable { float Weight = 1; UObject* Object = nullptr; FWeightedBlendable(); FWeightedBlendable(float W, UObject* O); };
struct FWeightedBlendables { TArray<FWeightedBlendable> Array; };
struct FPostProcessSettings { FWeightedBlendables WeightedBlendables; bool bOverride_VignetteIntensity = false; float VignetteIntensity = 0.4f; bool bOverride_AutoExposureBias = false; float AutoExposureBias = 0; bool bOverride_BloomIntensity = false; float BloomIntensity = 0; void AddBlendable(UObject* O, float W); };
class UCameraComponent : public USceneComponent { public: float FieldOfView = 90; bool bUsePawnControlRotation = false; void SetFieldOfView(float F); bool bConstrainAspectRatio = false; FPostProcessSettings PostProcessSettings; float PostProcessBlendWeight = 1; };
class USpringArmComponent : public USceneComponent { public: float TargetArmLength = 300; FVector SocketOffset, TargetOffset; bool bUsePawnControlRotation = false; bool bDoCollisionTest = true; bool bEnableCameraLag = false; bool bEnableCameraRotationLag = false; float CameraLagSpeed = 10, CameraRotationLagSpeed = 10, ProbeSize = 12; bool bInheritPitch = true, bInheritYaw = true, bInheritRoll = true; static const FName SocketName; FVector GetUnfixedCameraPosition() const; bool IsCollisionFixApplied() const; };
class ACameraActor : public AActor { public: UCameraComponent* GetCameraComponent() const; };

// ---------- gameplay statics and libraries ----------
class USoundAttenuation : public UObject {}; class USoundConcurrency : public UObject {};
class USoundBase : public UObject { public: float GetDuration() const; }; class USoundWave : public USoundBase {}; class USoundCue : public USoundBase {}; class UMetaSoundSource : public USoundBase {};
class USoundClass : public UObject {}; class USoundMix : public UObject {};
class USaveGame : public UObject {};
using FAsyncSaveGameToSlotDelegate = TDelegate<void(const FString&, int32, bool)>;
using FAsyncLoadGameFromSlotDelegate = TDelegate<void(const FString&, int32, USaveGame*)>;
class UParticleSystem : public UObject {}; class UParticleSystemComponent : public UPrimitiveComponent {};
class UMaterialInterface : public UObject {};
class UMaterial : public UMaterialInterface {};
class UMaterialInstance : public UMaterialInterface {};
class UMaterialInstanceConstant : public UMaterialInstance {};
class UMaterialInstanceDynamic : public UMaterialInstance { public: static UMaterialInstanceDynamic* Create(UMaterialInterface* Parent, UObject* Outer, FName Name = NAME_None); void SetScalarParameterValue(FName N, float V); void SetVectorParameterValue(FName N, const FLinearColor& V); void SetTextureParameterValue(FName N, class UTexture* T); float K2_GetScalarParameterValue(FName N); };
class UMaterialParameterCollection : public UObject {};
class UKismetMaterialLibrary : public UObject { public: static void SetScalarParameterValue(UObject* W, UMaterialParameterCollection* C, FName N, float V); static void SetVectorParameterValue(UObject* W, UMaterialParameterCollection* C, FName N, const FLinearColor& V); static float GetScalarParameterValue(UObject* W, UMaterialParameterCollection* C, FName N); };
class UTexture : public UObject {}; class UTexture2D : public UTexture {}; class UTextureRenderTarget2D : public UTexture {};
class UDecalComponent : public USceneComponent { public: void SetFadeOut(float Start, float Dur, bool bDestroy = true); void SetFadeScreenSize(float S); FVector DecalSize; };
class UStaticMesh : public UObject {};
namespace EPhysicalSurface_ { }
enum EPhysicalSurface { SurfaceType_Default, SurfaceType1, SurfaceType2, SurfaceType3, SurfaceType4, SurfaceType5, SurfaceType6, SurfaceType_Max };
class UPhysicalMaterial : public UObject { public: TEnumAsByte<EPhysicalSurface> SurfaceType; float Friction = 0.7f; float Restitution = 0.3f; static EPhysicalSurface DetermineSurfaceType(const UPhysicalMaterial* M); };
enum class EAttachLocation_Type { KeepRelativeOffset, KeepWorldPosition, SnapToTarget, SnapToTargetIncludingScale };
namespace EAttachLocation { enum Type { KeepRelativeOffset, KeepWorldPosition, SnapToTarget, SnapToTargetIncludingScale }; }
class UGameplayStatics : public UObject {
public:
    static APlayerController* GetPlayerController(const UObject* W, int32 Index); static ACharacter* GetPlayerCharacter(const UObject* W, int32 Index); static APawn* GetPlayerPawn(const UObject* W, int32 Index); static APlayerCameraManager* GetPlayerCameraManager(const UObject* W, int32 Index);
    static AGameModeBase* GetGameMode(const UObject* W); static AGameStateBase* GetGameState(const UObject* W); static UGameInstance* GetGameInstance(const UObject* W); static APlayerState* GetPlayerState(const UObject* W, int32 Index);
    static void OpenLevel(const UObject* W, FName Level, bool bAbsolute = true, FString Options = FString()); static FString GetCurrentLevelName(const UObject* W, bool bRemovePrefix = true);
    static float ApplyDamage(AActor* Damaged, float Base, AController* Instigator, AActor* Causer, TSubclassOf<UDamageType> Type);
    static float ApplyPointDamage(AActor* Damaged, float Base, const FVector& Dir, const FHitResult& Hit, AController* Instigator, AActor* Causer, TSubclassOf<UDamageType> Type);
    static bool ApplyRadialDamage(const UObject* W, float Base, const FVector& Origin, float Radius, TSubclassOf<UDamageType> Type, const TArray<AActor*>& Ignore, AActor* Causer = nullptr, AController* Instigator = nullptr, bool bFullDamage = false, ECollisionChannel Prevent = ECC_Visibility);
    static bool ApplyRadialDamageWithFalloff(const UObject* W, float Base, float Min, const FVector& Origin, float Inner, float Outer, float Falloff, TSubclassOf<UDamageType> Type, const TArray<AActor*>& Ignore, AActor* Causer = nullptr, AController* Instigator = nullptr, ECollisionChannel Prevent = ECC_Visibility);
    static void PlaySoundAtLocation(const UObject* W, USoundBase* S, FVector L, float Vol = 1.f, float Pitch = 1.f, float Start = 0.f, USoundAttenuation* A = nullptr, USoundConcurrency* C = nullptr, AActor* Owner = nullptr);
    static void PlaySoundAtLocation(const UObject* W, USoundBase* S, FVector L, FRotator R, float Vol = 1.f, float Pitch = 1.f, float Start = 0.f, USoundAttenuation* A = nullptr);
    static void PlaySound2D(const UObject* W, USoundBase* S, float Vol = 1.f, float Pitch = 1.f, float Start = 0.f);
    static UAudioComponent* SpawnSoundAttached(USoundBase* S, USceneComponent* C, FName Socket = NAME_None, FVector L = FVector(), int Loc = 0, bool bStop = false, float Vol = 1.f, float Pitch = 1.f);
    static UAudioComponent* SpawnSoundAtLocation(const UObject* W, USoundBase* S, FVector L, FRotator R = FRotator(), float Vol = 1.f, float Pitch = 1.f);
    static UAudioComponent* SpawnSound2D(const UObject* W, USoundBase* S, float Vol = 1.f, float Pitch = 1.f, float Start = 0.f, USoundConcurrency* C = nullptr, bool bPersist = false, bool bAutoDestroy = true);
    static void SetSoundMixClassOverride(const UObject* W, USoundMix* M, USoundClass* C, float Vol = 1.f, float Pitch = 1.f, float Fade = 1.f, bool bApply = true); static void PushSoundMixModifier(const UObject* W, USoundMix* M);
    static UParticleSystemComponent* SpawnEmitterAtLocation(const UObject* W, UParticleSystem* T, FVector L, FRotator R = FRotator(), bool bAutoDestroy = true);
    static UDecalComponent* SpawnDecalAtLocation(const UObject* W, UMaterialInterface* M, FVector Size, FVector L, FRotator R = FRotator(-90, 0, 0), float Life = 0);
    static UDecalComponent* SpawnDecalAttached(UMaterialInterface* M, FVector Size, USceneComponent* C, FName Bone = NAME_None, FVector L = FVector(), FRotator R = FRotator(), int Loc = 0, float Life = 0);
    static void GetAllActorsOfClass(const UObject* W, TSubclassOf<AActor> C, TArray<AActor*>& Out); static AActor* GetActorOfClass(const UObject* W, TSubclassOf<AActor> C); static void GetAllActorsWithTag(const UObject* W, FName Tag, TArray<AActor*>& Out); static void GetAllActorsWithInterface(const UObject* W, TSubclassOf<UInterface> I, TArray<AActor*>& Out);
    static void SetGamePaused(const UObject* W, bool b); static bool IsGamePaused(const UObject* W); static void SetGlobalTimeDilation(const UObject* W, float D); static float GetGlobalTimeDilation(const UObject* W); static float GetTimeSeconds(const UObject* W); static float GetWorldDeltaSeconds(const UObject* W); static float GetRealTimeSeconds(const UObject* W);
    static USaveGame* CreateSaveGameObject(TSubclassOf<USaveGame> C); static bool SaveGameToSlot(USaveGame* S, const FString& Slot, int32 User); static USaveGame* LoadGameFromSlot(const FString& Slot, int32 User); static bool DoesSaveGameExist(const FString& Slot, int32 User); static bool DeleteGameInSlot(const FString& Slot, int32 User);
    static void AsyncSaveGameToSlot(USaveGame* S, const FString& Slot, int32 User, TDelegate<void(const FString&, int32, bool)> Done = TDelegate<void(const FString&, int32, bool)>());
    static void AsyncLoadGameFromSlot(const FString& Slot, int32 User, TDelegate<void(const FString&, int32, USaveGame*)> Done);
    static bool SaveDataToSlot(const TArray<uint8>& D, const FString& Slot, int32 User); static bool LoadDataFromSlot(TArray<uint8>& D, const FString& Slot, int32 User);
    static bool ProjectWorldToScreen(APlayerController* PC, const FVector& W, FVector2D& S, bool bRelative = false); static bool DeprojectScreenToWorld(APlayerController* PC, const FVector2D& S, FVector& L, FVector& D);
    static bool SuggestProjectileVelocity_CustomArc(const UObject* W, FVector& Out, FVector Start, FVector End, float Gravity = 0, float Arc = 0.5f);
    static void PlayWorldCameraShake(const UObject* W, TSubclassOf<UCameraShakeBase> S, FVector Epicenter, float Inner, float Outer, float Falloff = 1.f, bool bOrient = false);
    static AActor* BeginDeferredActorSpawnFromClass(const UObject* W, TSubclassOf<AActor> C, const FTransform& T, ESpawnActorCollisionHandlingMethod M = ESpawnActorCollisionHandlingMethod::Undefined, AActor* Owner = nullptr);
    static AActor* FinishSpawningActor(AActor* A, const FTransform& T);
    static FString GetPlatformName(); static int32 GetIntOption(const FString& Options, const FString& Key, int32 Default); static FString ParseOption(FString Options, const FString& Key); static bool HasOption(FString Options, const FString& Key);
    static void LoadStreamLevel(const UObject* W, FName Level, bool bMakeVisible, bool bShouldBlock, struct FLatentActionInfo Info); static void UnloadStreamLevel(const UObject* W, FName Level, struct FLatentActionInfo Info, bool bShouldBlock);
    static bool AreAnyListenersWithinRange(const UObject* W, const FVector& L, float R);
};
struct FLatentActionInfo { FLatentActionInfo() {} FLatentActionInfo(int32 L, int32 U, const TCHAR* F, UObject* O); int32 Linkage = 0; int32 UUID = 0; FName ExecutionFunction; UObject* CallbackTarget = nullptr; };
class UKismetSystemLibrary : public UObject {
public:
    static void PrintString(const UObject* W, const FString& S = FString("Hello"), bool bScreen = true, bool bLog = true, FLinearColor C = FLinearColor(0, 0.66f, 1), float Dur = 2.f, const FName Key = NAME_None);
    static bool LineTraceSingle(const UObject* W, const FVector a, const FVector b, ETraceTypeQuery T, bool bComplex, const TArray<AActor*>& Ignore, EDrawDebugTrace::Type D, FHitResult& Out, bool bIgnoreSelf, FLinearColor TC = FLinearColor::Red, FLinearColor HC = FLinearColor::Green, float Time = 5.f);
    static bool SphereTraceSingle(const UObject* W, const FVector a, const FVector b, float R, ETraceTypeQuery T, bool bComplex, const TArray<AActor*>& Ignore, EDrawDebugTrace::Type D, FHitResult& Out, bool bIgnoreSelf, FLinearColor TC = FLinearColor::Red, FLinearColor HC = FLinearColor::Green, float Time = 5.f);
    static bool SphereTraceMulti(const UObject* W, const FVector a, const FVector b, float R, ETraceTypeQuery T, bool bComplex, const TArray<AActor*>& Ignore, EDrawDebugTrace::Type D, TArray<FHitResult>& Out, bool bIgnoreSelf, FLinearColor TC = FLinearColor::Red, FLinearColor HC = FLinearColor::Green, float Time = 5.f);
    static bool SphereOverlapActors(const UObject* W, const FVector P, float R, const TArray<TEnumAsByte<EObjectTypeQuery>>& Types, UClass* Filter, const TArray<AActor*>& Ignore, TArray<AActor*>& Out);
    static void QuitGame(const UObject* W, APlayerController* PC, int QuitPreference, bool bIgnorePlatform); static void ExecuteConsoleCommand(const UObject* W, const FString& C, APlayerController* PC = nullptr);
    static FString GetDisplayName(const UObject* O); static FString GetObjectName(const UObject* O); static bool IsServer(const UObject* W); static bool IsStandalone(const UObject* W); static bool IsDedicatedServer(const UObject* W); static FString GetPlatformUserName(); static FString GetProjectSavedDirectory();
    static void Delay(const UObject* W, float D, FLatentActionInfo Info); static void MoveComponentTo(USceneComponent* C, FVector L, FRotator R, bool bEaseOut, bool bEaseIn, float Time, bool bForceShortest, int Action, FLatentActionInfo Info);
    static void DrawDebugLine(const UObject* W, const FVector a, const FVector b, FLinearColor C, float Dur = 0, float Thick = 0);
};
namespace EQuitPreference { enum Type { Quit, Background }; }
class UKismetMathLibrary : public UObject {
public:
    static FRotator FindLookAtRotation(const FVector& a, const FVector& b); static FRotator MakeRotFromX(const FVector& X); static FRotator MakeRotFromXZ(const FVector& X, const FVector& Z); static FRotator MakeRotFromZ(const FVector& Z); static FRotator RInterpTo(FRotator c, FRotator t, float dt, float s); static FRotator NormalizedDeltaRotator(FRotator a, FRotator b); static FRotator ComposeRotators(FRotator a, FRotator b);
    static FVector GetForwardVector(FRotator R); static FVector GetRightVector(FRotator R); static FVector GetUpVector(FRotator R); static FVector RandomUnitVectorInConeInDegrees(FVector Dir, float Half); static FVector RandomPointInBoundingBox(const FVector& C, const FVector& E); static FVector VInterpTo(FVector c, FVector t, float dt, float s);
    static float RandomFloatInRange(float a, float b); static int32 RandomIntegerInRange(int32 a, int32 b); static bool RandomBoolWithWeight(float W); static float MapRangeClamped(double v, double a, double b, double c, double d); static float FInterpTo(float c, float t, float dt, float s); static double Vector_Distance(FVector a, FVector b);
    static FVector InverseTransformDirection(const FTransform& T, FVector D); static FVector TransformDirection(const FTransform& T, FVector D); static FVector InverseTransformLocation(const FTransform& T, FVector L); static FTransform MakeTransform(FVector L, FRotator R, FVector S = FVector(1, 1, 1));
    static float Ease(float a, float b, float t, int Func, float Exp = 2, int Steps = 2);
};
class UKismetStringLibrary : public UObject { public: static FString Conv_IntToString(int32 V); static FString Conv_FloatToString(float V); static FString Conv_VectorToString(FVector V); static FString TimeSecondsToString(float S); };
class UKismetTextLibrary : public UObject { public: static FText Conv_IntToText(int32 V, bool bSign = false, bool bGroup = true, int32 Min = 1, int32 Max = 324); static FText Conv_FloatToText(float V, int Round, bool bSign = false, bool bGroup = true, int32 MinInt = 1, int32 MaxInt = 324, int32 MinFrac = 0, int32 MaxFrac = 3); static FText AsTimespan_Timespan(struct FTimespan T); };
class UBlueprintFunctionLibrary : public UObject {};
struct FTimespan { FTimespan() {} static FTimespan FromSeconds(double S); int32 GetMinutes() const; int32 GetSeconds() const; FString ToString(const TCHAR* Fmt) const; };
struct FDateTime { static FDateTime Now(); static FDateTime UtcNow(); FString ToString() const; FString ToString(const TCHAR* Fmt) const; int64 ToUnixTimestamp() const; bool operator<(const FDateTime& o) const; FTimespan operator-(const FDateTime& o) const; int32 GetYear() const; };
struct FPlatformTime { static double Seconds(); static uint32 Cycles(); };
struct FPlatformProcess { static void Sleep(float S); };
struct FPaths { static FString ProjectDir(); static FString ProjectSavedDir(); static FString ProjectContentDir(); static FString ProjectConfigDir(); static FString Combine(const FString& a, const FString& b); static FString Combine(const FString& a, const FString& b, const FString& c); static FString GetBaseFilename(const FString& P, bool bRemovePath = true); static FString GetExtension(const FString& P, bool bDot = false); static bool FileExists(const FString& P); };
class IFileManager; enum EFileWrite { FILEWRITE_None = 0, FILEWRITE_Append = 8 };
struct FFileHelper { enum class EEncodingOptions { AutoDetect, ForceAnsi, ForceUnicode, ForceUTF8, ForceUTF8WithoutBOM }; static bool SaveStringToFile(const FString& S, const TCHAR* Path, EEncodingOptions E, IFileManager* FM = nullptr, uint32 Flags = 0); static bool LoadFileToString(FString& Out, const TCHAR* Path); static bool SaveStringToFile(const FString& S, const TCHAR* Path); static bool LoadFileToStringArray(TArray<FString>& Out, const TCHAR* Path); static bool SaveArrayToFile(const TArray<uint8>& D, const TCHAR* Path); static bool LoadFileToArray(TArray<uint8>& D, const TCHAR* Path); };
class IFileManager { public: static IFileManager& Get(); bool Delete(const TCHAR* P); void FindFiles(TArray<FString>& Out, const TCHAR* Dir, const TCHAR* Ext); };
struct FMemoryWriter : FArchive { FMemoryWriter(TArray<uint8>& D, bool bPersistent = false); };
struct FMemoryReader : FArchive { FMemoryReader(const TArray<uint8>& D, bool bPersistent = false); };
struct FObjectAndNameAsStringProxyArchive : FArchive { FObjectAndNameAsStringProxyArchive(FArchive& Inner, bool bLoadIfFindFails); bool ArIsSaveGame = false; bool ArNoDelta = false; };
struct FGuid { static FGuid NewGuid(); FString ToString() const; bool IsValid() const; bool operator==(const FGuid& o) const; bool operator<(const FGuid& o) const; };
inline uint32 GetTypeHash(const FGuid&) { return 0; }
struct FConfigCacheIni { bool GetInt(const TCHAR* S, const TCHAR* K, int32& V, const FString& F); bool GetFloat(const TCHAR* S, const TCHAR* K, float& V, const FString& F); void SetInt(const TCHAR* S, const TCHAR* K, int32 V, const FString& F); void Flush(bool bRemove, const FString& F = FString()); };
extern FConfigCacheIni* GConfig; extern FString GGameUserSettingsIni; extern FString GGameIni;
struct FAsyncTask_Fwd;
namespace ENamedThreads { enum Type { GameThread, AnyThread, AnyBackgroundThreadNormalTask, AnyHiPriThreadNormalTask }; }
template <typename F> void AsyncTask(ENamedThreads::Type Thread, F&& Function) { (void)Function; }
template <typename T> class TFuture { public: T Get() const; bool IsReady() const; };
enum class EAsyncExecution { TaskGraph, Thread, ThreadPool };
template <typename F> auto Async(EAsyncExecution E, F f) -> TFuture<decltype(f())>;
struct FStreamableHandle { bool HasLoadCompleted() const; UObject* GetLoadedAsset() const; };
struct FStreamableDelegate : TDelegate<void()> { using TDelegate<void()>::TDelegate; template <typename U> static FStreamableDelegate CreateUObject(U* o, void (U::*f)()); template <typename L> static FStreamableDelegate CreateLambda(L) { return FStreamableDelegate(); } template <typename L> static FStreamableDelegate CreateWeakLambda(UObject*, L) { return FStreamableDelegate(); } template <typename U, typename... P> static FStreamableDelegate CreateUObject(U* o, void (U::*f)(P...), P... p); };
struct FStreamableManager { TSharedPtr<FStreamableHandle> RequestAsyncLoad(const FSoftObjectPath& P, FStreamableDelegate D = FStreamableDelegate()); TSharedPtr<FStreamableHandle> RequestAsyncLoad(const TArray<FSoftObjectPath>& P, FStreamableDelegate D = FStreamableDelegate()); UObject* LoadSynchronous(const FSoftObjectPath& P); };
struct UAssetManager_Fwd;
class UAssetManager : public UObject { public: static UAssetManager& Get(); static FStreamableManager& GetStreamableManager(); TSharedPtr<FStreamableHandle> LoadPrimaryAsset(const struct FPrimaryAssetId& Id, const TArray<FName>& Bundles = TArray<FName>(), FStreamableDelegate D = FStreamableDelegate()); UObject* GetPrimaryAssetObject(const struct FPrimaryAssetId& Id) const; bool GetPrimaryAssetIdList(struct FPrimaryAssetType T, TArray<FPrimaryAssetId>& Out) const; };
struct FPrimaryAssetType { FPrimaryAssetType() {} FPrimaryAssetType(FName N); FPrimaryAssetType(const char* N); FName GetName() const; };
struct FPrimaryAssetId { FPrimaryAssetId() {} FPrimaryAssetId(FPrimaryAssetType T, FName N); FPrimaryAssetType PrimaryAssetType; FName PrimaryAssetName; bool IsValid() const; FString ToString() const; };
class UDataAsset : public UObject {};
class UPrimaryDataAsset : public UDataAsset { public: virtual FPrimaryAssetId GetPrimaryAssetId() const; };
struct FTableRowBase { virtual ~FTableRowBase() {} };
class UDataTable : public UObject { public: template <typename T> T* FindRow(FName Row, const FString& Context, bool bWarn = true) const; template <typename T> void GetAllRows(const FString& Context, TArray<T*>& Out) const; TArray<FName> GetRowNames() const; template <typename T> void ForeachRow(const FString& Context, TFunctionRef<void(const FName&, const T&)> F) const; };
struct FDataTableRowHandle { TObjectPtr<UDataTable> DataTable; FName RowName; template <typename T> T* GetRow(const FString& Context) const; bool IsNull() const; };
class UCurveFloat : public UObject { public: float GetFloatValue(float T) const; void GetTimeRange(float& Min, float& Max) const; };
class UCurveLinearColor : public UObject { public: FLinearColor GetLinearColorValue(float T) const; };
class UCurveVector : public UObject { public: FVector GetVectorValue(float T) const; };
struct FRuntimeFloatCurve { const struct FRichCurve* GetRichCurveConst() const; };
struct FRichCurve { float Eval(float T, float Default = 0) const; };

// ---------- subsystems and developer settings ----------
struct FSubsystemCollectionBase { template <typename T> T* InitializeDependency(); };
class USubsystem : public UObject { public: virtual bool ShouldCreateSubsystem(UObject* Outer) const; virtual void Initialize(FSubsystemCollectionBase& C); virtual void Deinitialize(); };
class UGameInstanceSubsystem : public USubsystem { public: UGameInstance* GetGameInstance() const; virtual UWorld* GetWorld() const override; };
class UWorldSubsystem : public USubsystem { public: virtual UWorld* GetWorld() const override; virtual void OnWorldBeginPlay(UWorld& W); };
class UTickableWorldSubsystem : public UWorldSubsystem { public: virtual void Tick(float dt); virtual struct TStatId GetStatId() const; };
struct TStatId {};
#define RETURN_QUICK_DECLARE_CYCLE_STAT(a, b) return TStatId();
class ULocalPlayerSubsystem : public USubsystem { public: ULocalPlayer* GetLocalPlayer() const; template <typename T> T* GetLocalPlayer() const; };
class UEngineSubsystem : public USubsystem {};
class UDeveloperSettings : public UObject { public: virtual FName GetCategoryName() const; };
class FTickableGameObject { public: virtual ~FTickableGameObject() {} virtual void Tick(float dt) = 0; virtual TStatId GetStatId() const = 0; virtual bool IsTickable() const; };
class UGameUserSettings : public UObject {
public:
    static UGameUserSettings* GetGameUserSettings(); void ApplySettings(bool bCheckForCommandLineOverrides); void SaveSettings(); void LoadSettings(bool bForceReload = false); void ApplyResolutionSettings(bool b); void ConfirmVideoMode();
    void SetScreenResolution(FIntPoint R); FIntPoint GetScreenResolution() const; void SetFullscreenMode(int M); int GetFullscreenMode() const; void SetVSyncEnabled(bool b); bool IsVSyncEnabled() const; void SetFrameRateLimit(float L); float GetFrameRateLimit() const;
    void SetOverallScalabilityLevel(int32 L); int32 GetOverallScalabilityLevel() const; void SetViewDistanceQuality(int32 L); void SetShadowQuality(int32 L); void SetTextureQuality(int32 L); void SetGlobalIlluminationQuality(int32 L); void SetPostProcessingQuality(int32 L); void SetAntiAliasingQuality(int32 L); void SetVisualEffectQuality(int32 L); void SetFoliageQuality(int32 L); void SetShadingQuality(int32 L); void SetReflectionQuality(int32 L);
    void RunHardwareBenchmark(int32 WorkScale = 10, float CPU = 1, float GPU = 1); void ApplyHardwareBenchmarkResults(); void SetResolutionScaleNormalized(float S); float GetResolutionScaleNormalized() const; void SetToDefaults();
    virtual void Serialize(FArchive& Ar) override;
};
namespace EWindowMode { enum Type { Fullscreen, WindowedFullscreen, Windowed }; }

// ---------- gameplay tags ----------
struct FGameplayTag { FGameplayTag() {} static FGameplayTag RequestGameplayTag(FName N, bool bError = true); bool MatchesTag(const FGameplayTag& T) const; bool MatchesTagExact(const FGameplayTag& T) const; bool IsValid() const; FName GetTagName() const; FString ToString() const; bool operator==(const FGameplayTag& o) const; bool operator!=(const FGameplayTag& o) const; bool operator<(const FGameplayTag& o) const; static const FGameplayTag EmptyTag; };
inline uint32 GetTypeHash(const FGameplayTag&) { return 0; }
struct FGameplayTagContainer { FGameplayTagContainer() {} FGameplayTagContainer(const FGameplayTag& T); void AddTag(const FGameplayTag& T); void AddTagFast(const FGameplayTag& T); bool RemoveTag(const FGameplayTag& T, bool bDeferParents = false); void AppendTags(const FGameplayTagContainer& O); bool HasTag(const FGameplayTag& T) const; bool HasTagExact(const FGameplayTag& T) const; bool HasAny(const FGameplayTagContainer& O) const; bool HasAll(const FGameplayTagContainer& O) const; bool HasAnyExact(const FGameplayTagContainer& O) const; int32 Num() const; bool IsEmpty() const; void Reset(); FString ToStringSimple() const; bool MatchesQuery(const struct FGameplayTagQuery& Q) const; static const FGameplayTagContainer EmptyContainer; };
struct FGameplayTagQuery { static FGameplayTagQuery MakeQuery_MatchAnyTags(const FGameplayTagContainer& C); static FGameplayTagQuery MakeQuery_MatchAllTags(const FGameplayTagContainer& C); static FGameplayTagQuery MakeQuery_MatchNoTags(const FGameplayTagContainer& C); bool Matches(const FGameplayTagContainer& C) const; bool IsEmpty() const; };
class IGameplayTagAssetInterface { public: virtual void GetOwnedGameplayTags(FGameplayTagContainer& Out) const = 0; virtual bool HasMatchingGameplayTag(FGameplayTag T) const; virtual bool HasAllMatchingGameplayTags(const FGameplayTagContainer& C) const; virtual bool HasAnyMatchingGameplayTags(const FGameplayTagContainer& C) const; };
class UGameplayTagAssetInterface : public UInterface {};
#define UE_DECLARE_GAMEPLAY_TAG_EXTERN(N) extern FGameplayTag N;
#define UE_DEFINE_GAMEPLAY_TAG(N, S) FGameplayTag N;
#define UE_DEFINE_GAMEPLAY_TAG_COMMENT(N, S, C) FGameplayTag N;
#define UE_DEFINE_GAMEPLAY_TAG_STATIC(N, S) static FGameplayTag N;
class UGameplayTagsManager { public: static UGameplayTagsManager& Get(); FGameplayTag RequestGameplayTag(FName N, bool bError = true) const; };

#include "UE_More.h"

struct FApp { static double GetDeltaTime(); static double GetCurrentTime(); static FString GetProjectName(); static FString GetBuildVersion(); };
