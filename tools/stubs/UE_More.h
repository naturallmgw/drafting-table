// Part three of the Unreal API model: animation, projectiles, UI (UMG and CommonUI), AI, networking,
// the Gameplay Ability System, Niagara, sessions and editor tools. Declarations only. Not the real engine.
#pragma once

// ---------- skeletal meshes and animation ----------
class USkeleton : public UObject {};
class USkeletalMesh : public UObject { public: USkeleton* GetSkeleton() const; };
class UPhysicsAsset : public UObject {};
class UAnimSequenceBase : public UObject { public: float GetPlayLength() const; };
class UAnimSequence : public UAnimSequenceBase {};
class UAnimMontage : public UAnimSequenceBase { public: int32 GetSectionIndex(FName N) const; FName GetSectionName(int32 I) const; int32 GetNumSections() const; float GetSectionLength(int32 I) const; };
class UBlendSpace : public UObject {};
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMontageEndedMCDelegate, UAnimMontage*, Montage, bool, bInterrupted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMontageBlendingOutStartedMCDelegate, UAnimMontage*, Montage, bool, bInterrupted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPlayMontageAnimNotifyDelegate, FName, NotifyName, const struct FBranchingPointNotifyPayload&, Payload);
struct FBranchingPointNotifyPayload {};
using FOnMontageEnded = TDelegate<void(UAnimMontage*, bool)>;
using FOnMontageBlendingOutStarted = TDelegate<void(UAnimMontage*, bool)>;
class UAnimInstance : public UObject {
public:
    virtual void NativeInitializeAnimation(); virtual void NativeUpdateAnimation(float DeltaSeconds); virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds); virtual void NativeBeginPlay(); virtual void NativeUninitializeAnimation();
    APawn* TryGetPawnOwner() const; AActor* GetOwningActor() const; USkeletalMeshComponent* GetOwningComponent() const; USkeletalMeshComponent* GetSkelMeshComponent() const;
    float Montage_Play(UAnimMontage* M, float Rate = 1.f, int ReturnType = 0, float Start = 0.f, bool bStopAll = true); void Montage_Stop(float Blend, const UAnimMontage* M = nullptr); void Montage_Pause(const UAnimMontage* M = nullptr); void Montage_Resume(const UAnimMontage* M);
    void Montage_JumpToSection(FName S, const UAnimMontage* M = nullptr); void Montage_SetNextSection(FName From, FName To, const UAnimMontage* M = nullptr); bool Montage_IsPlaying(const UAnimMontage* M) const; bool Montage_IsActive(const UAnimMontage* M) const; FName Montage_GetCurrentSection(const UAnimMontage* M = nullptr) const; void Montage_SetPlayRate(const UAnimMontage* M, float R = 1.f);
    void Montage_SetEndDelegate(FOnMontageEnded& D, UAnimMontage* M = nullptr); void Montage_SetBlendingOutDelegate(FOnMontageBlendingOutStarted& D, UAnimMontage* M = nullptr); bool IsAnyMontagePlaying() const; UAnimMontage* GetCurrentActiveMontage() const;
    FOnMontageEndedMCDelegate OnMontageEnded; FOnMontageBlendingOutStartedMCDelegate OnMontageBlendingOut; FPlayMontageAnimNotifyDelegate OnPlayMontageNotifyBegin;
    float GetCurveValue(FName C) const; bool GetCurveValue(FName C, float& Out) const; void SetRootMotionMode(int M); void LinkAnimClassLayers(TSubclassOf<UAnimInstance> C);
    float CalculateDirection(const FVector& Velocity, const FRotator& BaseRotation) const;
};
class UAnimNotify : public UObject { public: virtual void Notify(USkeletalMeshComponent* Mesh, UAnimSequenceBase* Anim, const struct FAnimNotifyEventReference& Ref); virtual FString GetNotifyName_Implementation() const; };
class UAnimNotifyState : public UObject { public: virtual void NotifyBegin(USkeletalMeshComponent* Mesh, UAnimSequenceBase* Anim, float Total, const struct FAnimNotifyEventReference& Ref); virtual void NotifyTick(USkeletalMeshComponent* Mesh, UAnimSequenceBase* Anim, float dt, const FAnimNotifyEventReference& Ref); virtual void NotifyEnd(USkeletalMeshComponent* Mesh, UAnimSequenceBase* Anim, const FAnimNotifyEventReference& Ref); };
struct FAnimNotifyEventReference {};
class UKismetAnimationLibrary : public UObject { public: static float CalculateDirection(const FVector& V, const FRotator& R); };
class USkinnedMeshComponent : public UMeshComponent { public: FName GetBoneName(int32 I) const; int32 GetBoneIndex(FName B) const; FVector GetBoneLocation(FName B, int Space = 0) const; FQuat GetBoneQuaternion(FName B, int Space = 0) const; void HideBoneByName(FName B, int Phys); void UnHideBoneByName(FName B); void SetLeaderPoseComponent(USkinnedMeshComponent* C, bool bForce = false); void SetSkinnedAssetAndUpdate(USkeletalMesh* M, bool bReinit = true); };
enum class EVisibilityBasedAnimTickOption : uint8 { AlwaysTickPoseAndRefreshBones, AlwaysTickPose, OnlyTickMontagesWhenNotRendered, OnlyTickPoseWhenRendered };
class USkeletalMeshComponent : public USkinnedMeshComponent {
public:
    UAnimInstance* GetAnimInstance() const; template <typename T> T* GetAnimInstance_T() const; void SetAnimInstanceClass(UClass* C); void SetSkeletalMesh(USkeletalMesh* M, bool bReinit = true); USkeletalMesh* GetSkeletalMeshAsset() const;
    void PlayAnimation(UAnimSequenceBase* A, bool bLoop); void SetAnimationMode(int M); void Stop(); bool IsPlaying() const;
    void SetAllBodiesSimulatePhysics(bool b); void SetAllPhysicsLinearVelocity(FVector V, bool bAdd = false); void SetAllBodiesBelowSimulatePhysics(FName Bone, bool b, bool bInclude = true); void SetAllBodiesBelowPhysicsBlendWeight(FName Bone, float W, bool bSkipCustom = false, bool bInclude = true); void SetAllBodiesPhysicsBlendWeight(float W, bool bSkipCustom = false);
    void SetPhysicsBlendWeight(float W); void ResetAllBodiesSimulatePhysics(); void SetSimulatePhysics(bool b); void WakeAllRigidBodies(); void SetAllMotorsAngularDriveParams(float Spring, float Damping, float Force, bool bSkipCustom = false);
    void AddImpulseToAllBodiesBelow(const FVector& I, FName Bone = NAME_None, bool bVelChange = false, bool bInclude = true); void SetConstraintMode_Dummy();
    TSubclassOf<UAnimInstance> AnimClass; bool bPauseAnims = false; void SetUpdateAnimationInEditor(bool b); void bEnableUpdateRateOptimizations_Dummy(); bool bEnableUpdateRateOptimizations = false; EVisibilityBasedAnimTickOption VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPose;
    void SetPlayRate(float R); FTransform GetBoneTransform(FName B, int Space = 0) const; FVector GetPhysicsLinearVelocity_Dummy() const; class UPhysicalAnimationComponent* Dummy2 = nullptr; FName FindClosestBone(FVector L, FVector* BoneLoc = nullptr, float Thresh = 0, bool bReq = false) const;
};
enum class EAnimationMode_ { };
namespace EAnimationMode { enum Type { AnimationBlueprint, AnimationSingleNode, AnimationCustomMode }; }
struct FPhysicalAnimationData { FName BodyName; bool bIsLocalSimulation = true; float OrientationStrength = 0, AngularVelocityStrength = 0, PositionStrength = 0, VelocityStrength = 0, MaxLinearForce = 0, MaxAngularForce = 0; };
class UPhysicalAnimationComponent : public UActorComponent { public: void SetSkeletalMeshComponent(USkeletalMeshComponent* C); void ApplyPhysicalAnimationSettingsBelow(FName Body, const FPhysicalAnimationData& D, bool bInclude = true); void ApplyPhysicalAnimationProfileBelow(FName Body, FName Profile, bool bInclude = true, bool bClear = false); void SetStrengthMultiplyer(float S); };

// ---------- projectiles and movement helpers ----------
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProjectileStopDelegate, const FHitResult&, ImpactResult);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnProjectileBounceDelegate, const FHitResult&, ImpactResult, const FVector&, ImpactVelocity);
class UProjectileMovementComponent : public UMovementComponent {
public:
    float InitialSpeed = 0, MaxSpeed = 0, ProjectileGravityScale = 1, Bounciness = 0.6f, Friction = 0.2f, BounceVelocityStopSimulatingThreshold = 5, HomingAccelerationMagnitude = 0;
    bool bRotationFollowsVelocity = false, bShouldBounce = false, bIsHomingProjectile = false, bSweepCollision = true, bAutoActivate_Dummy = true, bInitialVelocityInLocalSpace = true, bSimulationEnabled = true;
    TWeakObjectPtr<USceneComponent> HomingTargetComponent; FOnProjectileStopDelegate OnProjectileStop; FOnProjectileBounceDelegate OnProjectileBounce;
    void SetVelocityInLocalSpace(FVector V); void StopSimulating(const FHitResult& H); void SetUpdatedComponent(USceneComponent* C);
};
class URadialForceComponent : public USceneComponent { public: float Radius = 200, ImpulseStrength = 1000, ForceStrength = 10; bool bImpulseVelChange = false; void FireImpulse(); };

// ---------- widgets (UMG) ----------
enum class ESlateVisibility : uint8 { Visible, Collapsed, Hidden, HitTestInvisible, SelfHitTestInvisible };
struct FMargin { FMargin() {} FMargin(float u); FMargin(float h, float v); FMargin(float l, float t, float r, float b); };
struct FSlateColor { FSlateColor() {} FSlateColor(const FLinearColor& C); };
struct FSlateBrush { void SetResourceObject(UObject* O); void SetImageSize(FVector2D S); FLinearColor TintColor_Dummy; };
struct FGeometry { FVector2D GetLocalSize() const; FVector2D AbsoluteToLocal(FVector2D P) const; };
struct FPointerEvent { FVector2D GetScreenSpacePosition() const; FKey GetEffectingButton() const; bool IsMouseButtonDown(FKey K) const; };
struct FKeyEvent { FKey GetKey() const; };
struct FFocusEvent {};
struct FDragDropEvent : FPointerEvent {};
class FReply { public: static FReply Handled(); static FReply Unhandled(); FReply& DetectDrag(const TSharedRef<SWidget>& W, FKey K); };
struct FEventReply { FEventReply() {} FEventReply(bool b); FReply NativeReply = FReply::Unhandled(); };
class UWidget : public UObject {
public:
    void SetVisibility(ESlateVisibility V); ESlateVisibility GetVisibility() const; bool IsVisible() const; void SetIsEnabled(bool b); bool GetIsEnabled() const; void SetToolTipText(const FText& T); void SetToolTip(UWidget* W);
    void SetRenderOpacity(float O); void SetRenderScale(FVector2D S); void SetRenderTranslation(FVector2D T); void SetRenderTransformAngle(float A); void SetKeyboardFocus(); void SetFocus(); bool HasKeyboardFocus() const; void SetUserFocus(APlayerController* PC);
    class UPanelSlot* Slot = nullptr; APlayerController* GetOwningPlayer() const; void RemoveFromParent(); TSharedRef<SWidget> TakeWidget(); class UPanelWidget* GetParent() const; void SetCursor(int C);
};
class UPanelSlot : public UObject {};
class UPanelWidget : public UWidget { public: UPanelSlot* AddChild(UWidget* W); void ClearChildren(); int32 GetChildrenCount() const; UWidget* GetChildAt(int32 I) const; bool RemoveChild(UWidget* W); bool RemoveChildAt(int32 I); TArray<UWidget*> GetAllChildren() const; };
class UCanvasPanelSlot : public UPanelSlot { public: void SetPosition(FVector2D P); void SetSize(FVector2D S); void SetAlignment(FVector2D A); void SetAutoSize(bool b); FVector2D GetPosition() const; };
class UCanvasPanel : public UPanelWidget { public: UCanvasPanelSlot* AddChildToCanvas(UWidget* W); };
class UVerticalBox : public UPanelWidget { public: class UVerticalBoxSlot* AddChildToVerticalBox(UWidget* W); };
class UHorizontalBox : public UPanelWidget { public: class UHorizontalBoxSlot* AddChildToHorizontalBox(UWidget* W); };
class UVerticalBoxSlot : public UPanelSlot { public: void SetPadding(FMargin M); };
class UHorizontalBoxSlot : public UPanelSlot { public: void SetPadding(FMargin M); };
class UScrollBox : public UPanelWidget { public: void ScrollToEnd(); void ScrollToStart(); void ScrollWidgetIntoView(UWidget* W, bool bAnimate = true); };
class UUniformGridSlot : public UPanelSlot { public: void SetRow(int32 R); void SetColumn(int32 C); };
class UUniformGridPanel : public UPanelWidget { public: UUniformGridSlot* AddChildToUniformGrid(UWidget* W, int32 Row = 0, int32 Col = 0); };
class UWrapBox : public UPanelWidget {};
class UOverlay : public UPanelWidget {};
class USizeBox : public UPanelWidget { public: void SetWidthOverride(float W); void SetHeightOverride(float H); };
class UBorder : public UPanelWidget { public: void SetBrushColor(FLinearColor C); void SetContentColorAndOpacity(FLinearColor C); };
class UWidgetSwitcher : public UPanelWidget { public: void SetActiveWidgetIndex(int32 I); int32 GetActiveWidgetIndex() const; void SetActiveWidget(UWidget* W); };
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnButtonClickedEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnButtonHoverEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFloatValueChangedEvent, float, Value);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCheckBoxComponentStateChanged, bool, bIsChecked);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSelectionChangedEvent, FString, SelectedItem, int, SelectionType);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEditableTextBoxCommittedEvent, const FText&, Text, int, CommitMethod);
class UButton : public UPanelWidget { public: FOnButtonClickedEvent OnClicked; FOnButtonHoverEvent OnHovered, OnUnhovered, OnPressed, OnReleased; void SetBackgroundColor(FLinearColor C); bool IsHovered() const; };
class UTextBlock : public UWidget { public: void SetText(FText T); FText GetText() const; void SetColorAndOpacity(FSlateColor C); void SetJustification(int J); };
class URichTextBlock : public UWidget { public: void SetText(const FText& T); };
class UImage : public UWidget { public: void SetBrushFromTexture(UTexture2D* T, bool bMatchSize = false); void SetBrushFromMaterial(UMaterialInterface* M); void SetColorAndOpacity(FLinearColor C); void SetBrush(const FSlateBrush& B); class UMaterialInstanceDynamic* GetDynamicMaterial(); void SetBrushResourceObject(UObject* O); };
class UProgressBar : public UWidget { public: void SetPercent(float P); float GetPercent() const; void SetFillColorAndOpacity(FLinearColor C); };
class USlider : public UWidget { public: FOnFloatValueChangedEvent OnValueChanged; void SetValue(float V); float GetValue() const; void SetMinValue(float V); void SetMaxValue(float V); void SetStepSize(float S); };
class UCheckBox : public UWidget { public: FOnCheckBoxComponentStateChanged OnCheckStateChanged; void SetIsChecked(bool b); bool IsChecked() const; };
class UComboBoxString : public UWidget { public: FOnSelectionChangedEvent OnSelectionChanged; void AddOption(const FString& O); void ClearOptions(); void SetSelectedOption(FString O); void SetSelectedIndex(int32 I); FString GetSelectedOption() const; int32 GetSelectedIndex() const; int32 GetOptionCount() const; };
namespace ESelectInfo { enum Type { OnKeyPress, OnNavigation, OnMouseClick, Direct }; }
namespace ETextCommit { enum Type { Default, OnEnter, OnUserMovedFocus, OnCleared }; }
class UEditableTextBox : public UWidget { public: FOnEditableTextBoxCommittedEvent OnTextCommitted; FText GetText() const; void SetText(FText T); void SetHintText(FText T); };
class UCircularThrobber : public UWidget {};
class UNamedSlot : public UPanelWidget {};
class UWidgetAnimation : public UObject { public: float GetEndTime() const; };
class UDragDropOperation : public UObject { public: TObjectPtr<UObject> Payload; TObjectPtr<UWidget> DefaultDragVisual; FString Tag; int Pivot = 0; FVector2D Offset; };
namespace EDragPivot { enum Type { MouseDown, TopLeft, CenterCenter }; }
class IUserObjectListEntry { public: virtual void NativeOnListItemObjectSet(UObject* Item); };
class UUserObjectListEntry : public UInterface {};
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnListItemClickedDynamic, UObject*, Item);
class UListViewBase : public UWidget { public: void RegenerateAllEntries(); void RequestRefresh(); };
class UListView : public UListViewBase { public: void AddItem(UObject* I); void RemoveItem(UObject* I); void ClearListItems(); void SetListItems(const TArray<UObject*>& I); template <typename T> void SetListItems(const TArray<T*>& I); int32 GetNumItems() const; UObject* GetSelectedItem() const; void SetSelectedItem(const UObject* I); TMulticastDelegate<void(UObject*)>& OnItemClicked(); TMulticastDelegate<void(UObject*)>& OnItemSelectionChanged(); };
class UTileView : public UListView { public: void SetEntryWidth(float W); void SetEntryHeight(float H); };
enum class EUMGSequencePlayMode : uint8 { Forward, Reverse, PingPong };
class UWidgetTree : public UObject { public: template <typename T> T* ConstructWidget(TSubclassOf<UWidget> C = nullptr, FName N = NAME_None); };
class UUserWidget : public UWidget {
public:
    virtual bool Initialize(); virtual void NativeOnInitialized(); virtual void NativePreConstruct(); virtual void NativeConstruct(); virtual void NativeDestruct(); virtual void NativeTick(const FGeometry& G, float dt);
    virtual FReply NativeOnMouseButtonDown(const FGeometry& G, const FPointerEvent& E); virtual FReply NativeOnMouseButtonUp(const FGeometry& G, const FPointerEvent& E); virtual void NativeOnMouseEnter(const FGeometry& G, const FPointerEvent& E); virtual void NativeOnMouseLeave(const FPointerEvent& E);
    virtual FReply NativeOnKeyDown(const FGeometry& G, const FKeyEvent& E); virtual FReply NativeOnFocusReceived(const FGeometry& G, const FFocusEvent& E);
    virtual void NativeOnDragDetected(const FGeometry& G, const FPointerEvent& E, UDragDropOperation*& Out); virtual bool NativeOnDrop(const FGeometry& G, const FDragDropEvent& E, UDragDropOperation* Op); virtual void NativeOnDragCancelled(const FDragDropEvent& E, UDragDropOperation* Op); virtual bool NativeOnDragOver(const FGeometry& G, const FDragDropEvent& E, UDragDropOperation* Op); virtual void NativeOnDragEnter(const FGeometry& G, const FDragDropEvent& E, UDragDropOperation* Op); virtual void NativeOnDragLeave(const FDragDropEvent& E, UDragDropOperation* Op);
    void AddToViewport(int32 Z = 0); void AddToPlayerScreen(int32 Z = 0); bool IsInViewport() const; void SetOwningPlayer(APlayerController* PC); APawn* GetOwningPlayerPawn() const; template <typename T> T* GetOwningPlayerPawn() const; template <typename T> T* GetOwningPlayer() const; APlayerController* GetOwningPlayer() const;
    class UUMGSequencePlayer* PlayAnimation(UWidgetAnimation* A, float Start = 0, int32 Loops = 1, EUMGSequencePlayMode M = EUMGSequencePlayMode::Forward, float Speed = 1, bool bRestore = false); void StopAnimation(const UWidgetAnimation* A); bool IsAnimationPlaying(const UWidgetAnimation* A) const; void PlayAnimationForward(UWidgetAnimation* A, float Speed = 1, bool bRestore = false); void PlayAnimationReverse(UWidgetAnimation* A, float Speed = 1, bool bRestore = false);
    void SetPositionInViewport(FVector2D P, bool bRemoveDPIScale = true); void SetDesiredSizeInViewport(FVector2D S); void SetAlignmentInViewport(FVector2D A); bool IsFocusable_Dummy() const; void SetIsFocusable(bool b);
    TObjectPtr<UWidgetTree> WidgetTree; UWidget* GetWidgetFromName(const FName& N) const; UGameInstance* GetGameInstance() const; template <typename T> T* GetGameInstance() const;
};
template <typename T> T* CreateWidget(APlayerController* Owner, TSubclassOf<UUserWidget> C = T::StaticClass(), FName N = NAME_None);
template <typename T> T* CreateWidget(UWorld* Owner, TSubclassOf<UUserWidget> C = T::StaticClass(), FName N = NAME_None);
template <typename T> T* CreateWidget(UWidget* Owner, TSubclassOf<UUserWidget> C = T::StaticClass(), FName N = NAME_None);
template <typename T> T* CreateWidget(UGameInstance* Owner, TSubclassOf<UUserWidget> C = T::StaticClass(), FName N = NAME_None);
class UWidgetBlueprintLibrary : public UObject { public: static void SetInputMode_GameOnly(APlayerController* PC, bool bFlush = false); static void SetInputMode_UIOnlyEx(APlayerController* PC, UWidget* W = nullptr, int Lock = 0, bool bFlush = false); static void SetInputMode_GameAndUIEx(APlayerController* PC, UWidget* W = nullptr, int Lock = 0, bool bHide = true, bool bFlush = false); static UDragDropOperation* CreateDragDropOperation(TSubclassOf<UDragDropOperation> C); static FEventReply DetectDragIfPressed(const FPointerEvent& E, UWidget* W, FKey K); static void GetAllWidgetsOfClass(UObject* W, TArray<UUserWidget*>& Out, TSubclassOf<UUserWidget> C, bool bTopOnly = true); };
class UWidgetComponent : public UMeshComponent { public: void SetWidgetClass(TSubclassOf<UUserWidget> C); UUserWidget* GetUserWidgetObject() const; void SetWidgetSpace(int S); void SetDrawSize(FVector2D S); void SetWidget(UUserWidget* W); };
enum class EWidgetSpace : uint8 { World, Screen };
// CommonUI
class UCommonUserWidget : public UUserWidget {};
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWidgetActivationChanged_Dyn);
class UCommonActivatableWidget : public UCommonUserWidget { public: virtual void NativeOnActivated(); virtual void NativeOnDeactivated(); virtual UWidget* NativeGetDesiredFocusTarget() const; virtual TOptional<struct FUIInputConfig> GetDesiredInputConfig() const; virtual bool NativeOnHandleBackAction(); void ActivateWidget(); void DeactivateWidget(); bool IsActivated() const; TMulticastDelegate<void()>& OnActivated() const; TMulticastDelegate<void()>& OnDeactivated() const; bool bIsBackHandler = false; bool bAutoActivate = false; };
enum class ECommonInputMode : uint8 { Menu, Game, All };
enum class EMouseCaptureMode : uint8 { NoCapture, CapturePermanently, CapturePermanently_IncludingInitialMouseDown, CaptureDuringMouseDown, CaptureDuringRightMouseDown };
struct FUIInputConfig { FUIInputConfig() {} FUIInputConfig(ECommonInputMode Mode, EMouseCaptureMode Capture, bool bHide = true); };
class UCommonActivatableWidgetContainerBase : public UWidget { public: template <typename T> T* AddWidget(TSubclassOf<UCommonActivatableWidget> C); void RemoveWidget(UCommonActivatableWidget& W); UCommonActivatableWidget* GetActiveWidget() const; void ClearWidgets(); int32 GetNumWidgets() const; };
class UCommonActivatableWidgetStack : public UCommonActivatableWidgetContainerBase {};
class UCommonActivatableWidgetQueue : public UCommonActivatableWidgetContainerBase {};
class UCommonButtonBase : public UCommonUserWidget { public: TMulticastDelegate<void()>& OnClicked() const; void SetIsSelected(bool b, bool bGiveClickFeedback = true); bool GetSelected() const; void SetIsEnabled_Dummy(); virtual void NativeOnHovered(); virtual void NativeOnClicked(); void SetTriggeredInputAction(const struct FDataTableRowHandle& A); };
class UCommonTextBlock : public UTextBlock {};
class UCommonInputSubsystem : public ULocalPlayerSubsystem { public: static UCommonInputSubsystem* Get(const ULocalPlayer* LP); int GetCurrentInputType() const; TMulticastDelegate<void(int)> OnInputMethodChangedNative; };
enum class ECommonInputType : uint8 { MouseAndKeyboard, Gamepad, Touch, Count };
class UCommonGameViewportClient : public UObject {};
class UCommonUIActionRouterBase : public ULocalPlayerSubsystem {};

// ---------- AI ----------
namespace EPathFollowingResult { enum Type { Success, Blocked, OffPath, Aborted, Skipped_DEPRECATED, Invalid }; }
namespace EPathFollowingRequestResult { enum Type { Failed, AlreadyAtGoal, RequestSuccessful }; }
struct FAIRequestID { bool IsValid() const; static const FAIRequestID CurrentRequest; };
struct FPathFollowingResult { EPathFollowingResult::Type Code = EPathFollowingResult::Success; bool IsSuccess() const; bool IsFailure() const; bool IsInterrupted() const; };
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FAIMoveCompletedSignature, FAIRequestID, RequestID, EPathFollowingResult::Type, Result);
struct FAISenseID { bool operator==(const FAISenseID& o) const; bool IsValid() const; };
struct FAIStimulus { FAISenseID Type; FVector StimulusLocation, ReceiverLocation; float Strength = 1; FName Tag; bool WasSuccessfullySensed() const; bool IsActive() const; bool IsExpired() const; float GetAge() const; struct FAISenseID_Fwd* Dummy = nullptr; struct FAISenseID Type_Dummy() const; FAISenseID GetSenseID_Dummy() const; };
class UAISense : public UObject { public: template <typename T> static FAISenseID GetSenseID(); };
class UAISense_Sight : public UAISense {}; class UAISense_Hearing : public UAISense { public: static void ReportNoiseEvent(UObject* W, FVector L, float Loudness = 1.f, AActor* Instigator = nullptr, float MaxRange = 0.f, FName Tag = NAME_None); };
class UAISense_Damage : public UAISense { public: static void ReportDamageEvent(UObject* W, AActor* Damaged, AActor* Instigator, float Amount, FVector EventLoc, FVector HitLoc, FName Tag = NAME_None); };
class UAISense_Team : public UAISense {}; class UAISense_Touch : public UAISense {};
class UAISenseConfig : public UObject { public: void SetMaxAge(float A); TSubclassOf<UAISense> GetSenseImplementation() const; };
struct FAISenseAffiliationFilter { bool bDetectEnemies = true, bDetectNeutrals = false, bDetectFriendlies = false; };
class UAISenseConfig_Sight : public UAISenseConfig { public: float SightRadius = 3000, LoseSightRadius = 3500, PeripheralVisionAngleDegrees = 90, AutoSuccessRangeFromLastSeenLocation = -1, PointOfViewBackwardOffset = 0, NearClippingRadius = 0; FAISenseAffiliationFilter DetectionByAffiliation; };
class UAISenseConfig_Hearing : public UAISenseConfig { public: float HearingRange = 3000; FAISenseAffiliationFilter DetectionByAffiliation; };
class UAISenseConfig_Damage : public UAISenseConfig {};
template <typename T> FAISenseID UAISense_GetSenseID();
struct UAISenseIDHelper { };
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FActorPerceptionUpdatedDelegate, AActor*, Actor, FAIStimulus, Stimulus);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPerceptionUpdatedDelegate, const TArray<AActor*>&, UpdatedActors);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FActorPerceptionForgetUpdatedDelegate, AActor*, Actor);
class UAIPerceptionComponent : public UActorComponent { public: void ConfigureSense(UAISenseConfig& C); void SetDominantSense(TSubclassOf<UAISense> S); FActorPerceptionUpdatedDelegate OnTargetPerceptionUpdated; FPerceptionUpdatedDelegate OnPerceptionUpdated; FActorPerceptionForgetUpdatedDelegate OnTargetPerceptionForgotten; void GetCurrentlyPerceivedActors(TSubclassOf<UAISense> S, TArray<AActor*>& Out) const; void GetKnownPerceivedActors(TSubclassOf<UAISense> S, TArray<AActor*>& Out) const; void ForgetAll(); void RequestStimuliListenerUpdate(); };
class UAIPerceptionStimuliSourceComponent : public UActorComponent { public: void RegisterForSense(TSubclassOf<UAISense> S); void RegisterWithPerceptionSystem(); void UnregisterFromPerceptionSystem(); };
struct FGenericTeamId { FGenericTeamId(uint8 T = 255); uint8 GetId() const; static const FGenericTeamId NoTeam; bool operator==(const FGenericTeamId& o) const; };
namespace ETeamAttitude { enum Type { Friendly, Neutral, Hostile }; }
class IGenericTeamAgentInterface { public: virtual void SetGenericTeamId(const FGenericTeamId& Id); virtual FGenericTeamId GetGenericTeamId() const; virtual ETeamAttitude::Type GetTeamAttitudeTowards(const AActor& Other) const; };
class UBlackboardData : public UObject {};
class UBlackboardComponent : public UActorComponent {
public:
    UObject* GetValueAsObject(const FName& K) const; template <typename T> T* GetValueAsObject_T(const FName& K) const; FVector GetValueAsVector(const FName& K) const; bool GetValueAsBool(const FName& K) const; float GetValueAsFloat(const FName& K) const; int32 GetValueAsInt(const FName& K) const; uint8 GetValueAsEnum(const FName& K) const; FName GetValueAsName(const FName& K) const;
    void SetValueAsObject(const FName& K, UObject* V); void SetValueAsVector(const FName& K, FVector V); void SetValueAsBool(const FName& K, bool V); void SetValueAsFloat(const FName& K, float V); void SetValueAsInt(const FName& K, int32 V); void SetValueAsEnum(const FName& K, uint8 V); void SetValueAsName(const FName& K, FName V); void ClearValue(const FName& K);
    bool IsVectorValueSet(const FName& K) const;
};
class UBehaviorTree : public UObject { public: TObjectPtr<UBlackboardData> BlackboardAsset; };
class UBrainComponent : public UActorComponent { public: void StopLogic(const FString& Reason); void RestartLogic(); void PauseLogic(const FString& Reason); };
class AAIController;
class UBehaviorTreeComponent : public UBrainComponent { public: AActor* GetOwner_Dummy() const; void StartTree(UBehaviorTree& T); AAIController* GetAIOwner() const; UBlackboardComponent* GetBlackboardComponent() const; };
class UPathFollowingComponent : public UActorComponent { public: int GetStatus() const; };
struct FAIMoveRequest { FAIMoveRequest() {} FAIMoveRequest(const AActor* G); FAIMoveRequest(const FVector& G); void SetAcceptanceRadius(float R); void SetUsePathfinding(bool b); void SetAllowPartialPath(bool b); void SetCanStrafe(bool b); void SetReachTestIncludesAgentRadius(bool b); };
class AAIController : public AController {
public:
    FAIMoveCompletedSignature ReceiveMoveCompleted; TObjectPtr<UBrainComponent> BrainComponent; TObjectPtr<UAIPerceptionComponent> PerceptionComponent;
    EPathFollowingRequestResult::Type MoveToActor(AActor* G, float Acceptance = -1, bool bStopOnOverlap = true, bool bUsePathfinding = true, bool bCanStrafe = true, TSubclassOf<class UNavigationQueryFilter> Filter = nullptr, bool bAllowPartial = true);
    EPathFollowingRequestResult::Type MoveToLocation(const FVector& G, float Acceptance = -1, bool bStopOnOverlap = true, bool bUsePathfinding = true, bool bProjectDestinationToNavigation = false, bool bCanStrafe = true, TSubclassOf<UNavigationQueryFilter> Filter = nullptr, bool bAllowPartial = true);
    struct FPathFollowingRequestResult MoveTo(const FAIMoveRequest& R, void* Out = nullptr);
    virtual void OnMoveCompleted(FAIRequestID Id, const FPathFollowingResult& Result); virtual void StopMovement() override; UPathFollowingComponent* GetPathFollowingComponent() const; int GetMoveStatus() const;
    bool RunBehaviorTree(UBehaviorTree* T); UBlackboardComponent* GetBlackboardComponent() const; bool UseBlackboard(UBlackboardData* D, UBlackboardComponent*& Out); UBrainComponent* GetBrainComponent() const;
    void SetFocus(AActor* A, int Priority = 2); void SetFocalPoint(FVector P, int Priority = 2); void ClearFocus(int Priority = 2); AActor* GetFocusActor() const; UAIPerceptionComponent* GetAIPerceptionComponent() const; void SetPerceptionComponent(UAIPerceptionComponent& C);
    virtual void SetGenericTeamId(const FGenericTeamId& Id); virtual FGenericTeamId GetGenericTeamId() const; virtual ETeamAttitude::Type GetTeamAttitudeTowards(const AActor& Other) const; bool bStartAILogicOnPossess = true; bool bSetControlRotationFromPawnOrientation = true;
};
struct EPathFollowingStatus_Fwd; struct FNavPathSharedPtr_Fwd;
struct FPathFollowingRequestResult { FAIRequestID MoveId; EPathFollowingRequestResult::Type Code; };
namespace EAIFocusPriority { enum Type { Default, Move, Gameplay, LastFocusPriority }; }
class UNavigationQueryFilter : public UObject {};
struct FNavLocation { FVector Location; };
class UNavigationPath : public UObject { public: TArray<FVector> PathPoints; bool IsValid() const; float GetPathLength() const; };
class UNavigationSystemV1 : public UObject { public: static UNavigationSystemV1* GetCurrent(UWorld* W); template <typename T> static T* GetCurrent(UWorld* W); static UNavigationSystemV1* GetNavigationSystem(UObject* W); bool GetRandomReachablePointInRadius(const FVector& O, float R, FNavLocation& Out) const; bool GetRandomPointInNavigableRadius(const FVector& O, float R, FNavLocation& Out) const; bool ProjectPointToNavigation(const FVector& P, FNavLocation& Out, const FVector& Extent = FVector(-1, -1, -1)) const; static UNavigationPath* FindPathToLocationSynchronously(UObject* W, const FVector& S, const FVector& E, AActor* Ctx = nullptr); };
class UAIBlueprintHelperLibrary : public UObject { public: static void SimpleMoveToActor(AController* C, const AActor* G); static void SimpleMoveToLocation(AController* C, const FVector& G); static UBlackboardComponent* GetBlackboard(AActor* A); static AAIController* GetAIController(AActor* A); };
// Behavior tree nodes
namespace EBTNodeResult { enum Type { Succeeded, Failed, Aborted, InProgress }; }
struct FBlackboardKeySelector { FName SelectedKeyName; void AddObjectFilter(UObject* Owner, FName Prop, TSubclassOf<UObject> C); void AddVectorFilter(UObject* Owner, FName Prop); void AddBoolFilter(UObject* Owner, FName Prop); void AddIntFilter(UObject* Owner, FName Prop); void ResolveSelectedKey(const UBlackboardData& D); };
#define INIT_TASK_NODE_NOTIFY_FLAGS() do {} while (0)
class UBTNode : public UObject { public: template <typename T> T* CastInstanceNodeMemory(uint8* M) const { return reinterpret_cast<T*>(M); } FString NodeName; bool bCreateNodeInstance = false; virtual FString GetStaticDescription() const; virtual void InitializeFromAsset(UBehaviorTree& A); UBlackboardData* GetBlackboardAsset() const; };
class UBTTaskNode : public UBTNode { public: virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& C, uint8* Mem); virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& C, uint8* Mem); virtual void TickTask(UBehaviorTreeComponent& C, uint8* Mem, float dt); virtual void OnTaskFinished(UBehaviorTreeComponent& C, uint8* Mem, EBTNodeResult::Type R); void FinishLatentTask(UBehaviorTreeComponent& C, EBTNodeResult::Type R) const; bool bNotifyTick = false; bool bNotifyTaskFinished = false; virtual uint16 GetInstanceMemorySize() const; };
class UBTTask_BlackboardBase : public UBTTaskNode { public: FBlackboardKeySelector BlackboardKey; FName GetSelectedBlackboardKey() const; };
class UBTDecorator : public UBTNode { public: virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& C, uint8* Mem) const; int FlowAbortMode = 0; };
class UBTService : public UBTNode { public: float Interval = 0.5f; float RandomDeviation = 0.1f; virtual void TickNode(UBehaviorTreeComponent& C, uint8* Mem, float dt); virtual void OnBecomeRelevant(UBehaviorTreeComponent& C, uint8* Mem); bool bNotifyBecomeRelevant = false; bool bNotifyTick = true; };
class UBTService_BlackboardBase : public UBTService { public: FBlackboardKeySelector BlackboardKey; FName GetSelectedBlackboardKey() const; };
// EQS
class UEnvQuery : public UObject {};
namespace EEnvQueryRunMode { enum Type { SingleResult, RandomBest5Pct, RandomBest25Pct, AllMatching }; }
struct FEnvQueryItem { float Score = 0; };
struct FEnvQueryResult { TArray<FEnvQueryItem> Items; float GetItemScore(int32 I) const; bool IsSuccessful() const; FVector GetItemAsLocation(int32 I) const; AActor* GetItemAsActor(int32 I) const; int32 Items_Num() const; };
class UEnvQueryInstanceBlueprintWrapper : public UObject { public: TArray<FVector> GetResultsAsLocations() const; TArray<AActor*> GetResultsAsActors() const; TMulticastDelegate<void(UEnvQueryInstanceBlueprintWrapper*, int)> OnQueryFinishedEvent_Native; };
using FQueryFinishedSignature = TDelegate<void(TSharedPtr<FEnvQueryResult>)>;
struct FEnvQueryRequest { FEnvQueryRequest(const UEnvQuery* Q, UObject* Owner); FEnvQueryRequest& SetFloatParam(FName N, float V); int32 Execute(EEnvQueryRunMode::Type M, TDelegate<void(TSharedPtr<FEnvQueryResult>)> D); };
class UEnvQueryContext : public UObject { public: virtual void ProvideContext(struct FEnvQueryInstance& I, struct FEnvQueryContextData& D) const; };
struct FEnvQueryInstance { TWeakObjectPtr<UObject> Owner; };
struct FEnvQueryContextData {};
class UEnvQueryItemType_Actor { public: static void SetContextHelper(FEnvQueryContextData& D, const AActor* A); static void SetContextHelper(FEnvQueryContextData& D, const TArray<AActor*>& A); };
class UEnvQueryItemType_Point { public: static void SetContextHelper(FEnvQueryContextData& D, const FVector& P); };
// StateTree
namespace EStateTreeRunStatus_ { }
enum class EStateTreeRunStatus : uint8 { Running, Stopped, Succeeded, Failed, Unset };
struct FStateTreeExecutionContext { UObject* GetOwner() const; template <typename TNode> typename TNode::FInstanceDataType& GetInstanceData(const TNode& Node) const; UWorld* GetWorld() const; };
struct FStateTreeTransitionResult {};
struct FStateTreeNodeBase { virtual ~FStateTreeNodeBase() {} virtual const UStruct* GetInstanceDataType() const; };
struct FStateTreeTaskBase : FStateTreeNodeBase { virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& C, const FStateTreeTransitionResult& T) const; virtual void ExitState(FStateTreeExecutionContext& C, const FStateTreeTransitionResult& T) const; virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& C, const float dt) const; };
struct FStateTreeTaskCommonBase : FStateTreeTaskBase {};
struct FStateTreeConditionBase : FStateTreeNodeBase { virtual bool TestCondition(FStateTreeExecutionContext& C) const; };
struct FStateTreeConditionCommonBase : FStateTreeConditionBase {};
struct FStateTreeEvaluatorBase : FStateTreeNodeBase { virtual void TreeStart(FStateTreeExecutionContext& C) const; virtual void Tick(FStateTreeExecutionContext& C, const float dt) const; };
struct FStateTreeEvaluatorCommonBase : FStateTreeEvaluatorBase {};
class UStateTreeComponent : public UBrainComponent { public: void SendStateTreeEvent(const FGameplayTag& T); };
class UStateTreeAIComponent : public UStateTreeComponent {};
class UStateTreeTaskBlueprintBase : public UObject { public: virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& C, const FStateTreeTransitionResult& T); void FinishTask(bool bSucceeded = true); };
class USmartObjectComponent : public USceneComponent {};

// ---------- networking ----------
class FLifetimeProperty {};
enum ELifetimeCondition { COND_None, COND_InitialOnly, COND_OwnerOnly, COND_SkipOwner, COND_SimulatedOnly, COND_AutonomousOnly, COND_SimulatedOrPhysics, COND_InitialOrOwner, COND_Custom, COND_ReplayOrOwner, COND_SkipReplay };
enum class ELifetimeRepNotifyCondition { REPNOTIFY_OnChanged, REPNOTIFY_Always };
using ELifetimeRepNotifyCondition_t = ELifetimeRepNotifyCondition;
constexpr ELifetimeRepNotifyCondition REPNOTIFY_OnChanged = ELifetimeRepNotifyCondition::REPNOTIFY_OnChanged; constexpr ELifetimeRepNotifyCondition REPNOTIFY_Always = ELifetimeRepNotifyCondition::REPNOTIFY_Always;
struct FDoRepLifetimeParams { ELifetimeCondition Condition = COND_None; ELifetimeRepNotifyCondition RepNotifyCondition = REPNOTIFY_OnChanged; bool bIsPushBased = false; };
template <typename C, typename M> void UE_DoRepLifetime(TArray<FLifetimeProperty>& Out, M C::*Member);
#define DOREPLIFETIME(Class, Member) UE_DoRepLifetime<Class>(OutLifetimeProps, &Class::Member)
#define DOREPLIFETIME_CONDITION(Class, Member, Cond) UE_DoRepLifetime<Class>(OutLifetimeProps, &Class::Member)
#define DOREPLIFETIME_CONDITION_NOTIFY(Class, Member, Cond, Notify) UE_DoRepLifetime<Class>(OutLifetimeProps, &Class::Member)
#define DOREPLIFETIME_WITH_PARAMS_FAST(Class, Member, Params) UE_DoRepLifetime<Class>(OutLifetimeProps, &Class::Member)
#define MARK_PROPERTY_DIRTY_FROM_NAME(Class, Member, Obj) ((void)&Class::Member)
struct FVector_NetQuantize : FVector { FVector_NetQuantize() {} FVector_NetQuantize(const FVector& v) : FVector(v) {} };
struct FVector_NetQuantize10 : FVector { FVector_NetQuantize10() {} FVector_NetQuantize10(const FVector& v) : FVector(v) {} };
struct FVector_NetQuantize100 : FVector { FVector_NetQuantize100() {} FVector_NetQuantize100(const FVector& v) : FVector(v) {} };
struct FVector_NetQuantizeNormal : FVector { FVector_NetQuantizeNormal() {} FVector_NetQuantizeNormal(const FVector& v) : FVector(v) {} };
// Online sessions
class FOnlineSessionSettings { public: int32 NumPublicConnections = 0; bool bIsLANMatch = false; bool bUsesPresence = false; bool bAllowJoinInProgress = true; bool bShouldAdvertise = true; bool bAllowJoinViaPresence = true; bool bUseLobbiesIfAvailable = false; template <typename T> void Set(FName Key, const T& V, int Adv); template <typename T> void Get(FName Key, T& V) const; };
enum class EOnlineDataAdvertisementType_ { };
namespace EOnlineDataAdvertisementType { enum Type { DontAdvertise, ViaPingOnly, ViaOnlineService, ViaOnlineServiceAndPing }; }
class FOnlineSession { public: FOnlineSessionSettings SessionSettings; int32 NumOpenPublicConnections = 0; FString OwningUserName; };
class FOnlineSessionSearchResult { public: FOnlineSession Session; int32 PingInMs = 0; bool IsValid() const; FString GetSessionIdStr() const; };
class FOnlineSessionSearch { public: TArray<FOnlineSessionSearchResult> SearchResults; int32 MaxSearchResults = 1; bool bIsLanQuery = false; struct { template <typename T> void Set(FName K, const T& V, int Op); } QuerySettings; };
namespace EOnlineComparisonOp { enum Type { Equals, NotEquals, GreaterThan }; }
#define SEARCH_PRESENCE FName("PRESENCESEARCH")
#define SEARCH_LOBBIES FName("LOBBYSEARCH")
#define NAME_GameSession FName("GameSession")
namespace EOnJoinSessionCompleteResult { enum Type { Success, SessionIsFull, SessionDoesNotExist, CouldNotRetrieveAddress, AlreadyInSession, UnknownError }; }
using FOnCreateSessionCompleteDelegate = TDelegate<void(FName, bool)>;
using FOnFindSessionsCompleteDelegate = TDelegate<void(bool)>;
using FOnJoinSessionCompleteDelegate = TDelegate<void(FName, EOnJoinSessionCompleteResult::Type)>;
using FOnDestroySessionCompleteDelegate = TDelegate<void(FName, bool)>;
using FOnStartSessionCompleteDelegate = TDelegate<void(FName, bool)>;
class IOnlineSession {
public:
    FDelegateHandle AddOnCreateSessionCompleteDelegate_Handle(const FOnCreateSessionCompleteDelegate& D); void ClearOnCreateSessionCompleteDelegate_Handle(FDelegateHandle& H);
    FDelegateHandle AddOnFindSessionsCompleteDelegate_Handle(const FOnFindSessionsCompleteDelegate& D); void ClearOnFindSessionsCompleteDelegate_Handle(FDelegateHandle& H);
    FDelegateHandle AddOnJoinSessionCompleteDelegate_Handle(const FOnJoinSessionCompleteDelegate& D); void ClearOnJoinSessionCompleteDelegate_Handle(FDelegateHandle& H);
    FDelegateHandle AddOnDestroySessionCompleteDelegate_Handle(const FOnDestroySessionCompleteDelegate& D); void ClearOnDestroySessionCompleteDelegate_Handle(FDelegateHandle& H);
    bool CreateSession(int32 HostingPlayerNum, FName SessionName, const FOnlineSessionSettings& S); bool CreateSession(const struct FUniqueNetId& Host, FName SessionName, const FOnlineSessionSettings& S);
    bool FindSessions(int32 PlayerNum, const TSharedRef<FOnlineSessionSearch>& S); bool FindSessions(const FUniqueNetId& P, const TSharedRef<FOnlineSessionSearch>& S);
    bool JoinSession(int32 PlayerNum, FName SessionName, const FOnlineSessionSearchResult& R); bool JoinSession(const FUniqueNetId& P, FName SessionName, const FOnlineSessionSearchResult& R);
    bool DestroySession(FName SessionName); bool StartSession(FName SessionName); bool GetResolvedConnectString(FName SessionName, FString& Out); class FNamedOnlineSession* GetNamedSession(FName SessionName);
};
struct FUniqueNetId {};
class FNamedOnlineSession : public FOnlineSession {};
using IOnlineSessionPtr = TSharedPtr<IOnlineSession>;
class IOnlineSubsystem { public: static IOnlineSubsystem* Get(const FName& Name = NAME_None); IOnlineSessionPtr GetSessionInterface() const; FName GetSubsystemName() const; };
namespace Online { IOnlineSessionPtr GetSessionInterface(const UWorld* W); }
enum ETravelType { TRAVEL_Absolute, TRAVEL_Partial, TRAVEL_Relative };

// ---------- Gameplay Ability System ----------
struct FGameplayAttributeData { FGameplayAttributeData() {} FGameplayAttributeData(float V); float GetBaseValue() const; float GetCurrentValue() const; void SetBaseValue(float V); void SetCurrentValue(float V); };
struct FGameplayAttribute { FGameplayAttribute() {} bool IsValid() const; bool operator==(const FGameplayAttribute& o) const; FString GetName() const; };
class UAttributeSet;
struct FGameplayEffectModCallbackData { const struct FGameplayEffectSpec& EffectSpec; struct FGameplayModifierEvaluatedData& EvaluatedData; class UAbilitySystemComponent& Target; };
struct FGameplayModifierEvaluatedData { FGameplayAttribute Attribute; float Magnitude = 0; };
class UAttributeSet : public UObject { public: virtual void PreAttributeChange(const FGameplayAttribute& A, float& NewValue); virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& D); virtual bool PreGameplayEffectExecute(FGameplayEffectModCallbackData& D); virtual void PreAttributeBaseChange(const FGameplayAttribute& A, float& NewValue) const; class UAbilitySystemComponent* GetOwningAbilitySystemComponent() const; AActor* GetOwningActor() const; };
#define GAMEPLAYATTRIBUTE_PROPERTY_GETTER(C, P) static FGameplayAttribute Get##P##Attribute();
#define GAMEPLAYATTRIBUTE_VALUE_GETTER(P) float Get##P() const { return P.GetCurrentValue(); }
#define GAMEPLAYATTRIBUTE_VALUE_SETTER(P) void Set##P(float V) { P.SetBaseValue(V); }
#define GAMEPLAYATTRIBUTE_VALUE_INITTER(P) void Init##P(float V) { P.SetBaseValue(V); P.SetCurrentValue(V); }
#define GAMEPLAYATTRIBUTE_REPNOTIFY(C, P, Old) ((void)Old)
struct FGameplayEffectContextHandle { void AddSourceObject(const UObject* O); void AddInstigator(AActor* I, AActor* C); bool IsValid() const; };
struct FGameplayEffectSpec { void SetSetByCallerMagnitude(FGameplayTag T, float M); float GetSetByCallerMagnitude(FGameplayTag T, bool bWarn = true, float Default = 0) const; FGameplayEffectContextHandle GetContext() const; float GetLevel() const; };
struct FGameplayEffectSpecHandle { FGameplayEffectSpec* Data_Get() const; TSharedPtr<FGameplayEffectSpec> Data; bool IsValid() const; };
struct FActiveGameplayEffectHandle { bool IsValid() const; };
class UGameplayEffect : public UObject {};
class UGameplayAbility;
struct FGameplayAbilitySpecHandle { bool IsValid() const; };
struct FGameplayAbilitySpec { FGameplayAbilitySpec() {} FGameplayAbilitySpec(TSubclassOf<UGameplayAbility> C, int32 Level = 1, int32 InputID = -1, UObject* Source = nullptr); FGameplayAbilitySpec(UGameplayAbility* A, int32 Level = 1, int32 InputID = -1, UObject* Source = nullptr); FGameplayAbilitySpecHandle Handle; UGameplayAbility* Ability = nullptr; int32 Level = 1; int32 InputID = -1; FGameplayTagContainer DynamicAbilityTags; FGameplayTagContainer& GetDynamicSpecSourceTags(); bool IsActive() const; };
struct FGameplayAbilityActorInfo { TWeakObjectPtr<AActor> OwnerActor; TWeakObjectPtr<AActor> AvatarActor; TWeakObjectPtr<APlayerController> PlayerController; TWeakObjectPtr<UAbilitySystemComponent> AbilitySystemComponent; TWeakObjectPtr<USkeletalMeshComponent> SkeletalMeshComponent; TWeakObjectPtr<UCharacterMovementComponent> MovementComponent_Dummy; };
struct FGameplayAbilityActivationInfo {};
struct FGameplayEventData { FGameplayTag EventTag; const AActor* Instigator = nullptr; const AActor* Target = nullptr; float EventMagnitude = 0; };
struct FGameplayCueParameters { FVector Location, Normal; float RawMagnitude = 0; };
namespace EGameplayAbilityInstancingPolicy { enum Type { NonInstanced, InstancedPerActor, InstancedPerExecution }; }
namespace EGameplayAbilityNetExecutionPolicy { enum Type { LocalPredicted, LocalOnly, ServerInitiated, ServerOnly }; }
namespace EGameplayEffectReplicationMode_ { }
enum class EGameplayEffectReplicationMode : uint8 { Minimal, Mixed, Full };
DECLARE_MULTICAST_DELEGATE_OneParam(FOnGameplayAttributeValueChange_Fwd, float);
struct FOnAttributeChangeData { FGameplayAttribute Attribute; float NewValue = 0; float OldValue = 0; };
using FOnGameplayAttributeValueChange = TMulticastDelegate<void(const FOnAttributeChangeData&)>;
class UAbilitySystemComponent : public UActorComponent {
public:
    void InitAbilityActorInfo(AActor* Owner, AActor* Avatar); FGameplayAbilitySpecHandle GiveAbility(const FGameplayAbilitySpec& S); void ClearAbility(const FGameplayAbilitySpecHandle& H); void ClearAllAbilities();
    bool TryActivateAbility(FGameplayAbilitySpecHandle H, bool bAllowRemote = true); bool TryActivateAbilityByClass(TSubclassOf<UGameplayAbility> C, bool bAllowRemote = true); bool TryActivateAbilitiesByTag(const FGameplayTagContainer& T, bool bAllowRemote = true); void CancelAbilities(const FGameplayTagContainer* With = nullptr, const FGameplayTagContainer* Without = nullptr, UGameplayAbility* Ignore = nullptr);
    FGameplayEffectSpecHandle MakeOutgoingSpec(TSubclassOf<UGameplayEffect> C, float Level, FGameplayEffectContextHandle Ctx) const; FGameplayEffectContextHandle MakeEffectContext() const;
    FActiveGameplayEffectHandle ApplyGameplayEffectSpecToSelf(const FGameplayEffectSpec& S); FActiveGameplayEffectHandle ApplyGameplayEffectSpecToTarget(const FGameplayEffectSpec& S, UAbilitySystemComponent* T); FActiveGameplayEffectHandle ApplyGameplayEffectToSelf(const UGameplayEffect* E, float Level, const FGameplayEffectContextHandle& Ctx); bool RemoveActiveGameplayEffect(FActiveGameplayEffectHandle H, int32 Stacks = -1);
    float GetNumericAttribute(const FGameplayAttribute& A) const; void SetNumericAttributeBase(const FGameplayAttribute& A, float V); FOnGameplayAttributeValueChange& GetGameplayAttributeValueChangeDelegate(FGameplayAttribute A);
    template <typename T> const T* GetSet() const; const UAttributeSet* InitStats(TSubclassOf<UAttributeSet> C, const UDataTable* D); void AddAttributeSetSubobject(UAttributeSet* S);
    void AddLooseGameplayTag(const FGameplayTag& T, int32 Count = 1); void RemoveLooseGameplayTag(const FGameplayTag& T, int32 Count = 1); bool HasMatchingGameplayTag(FGameplayTag T) const; bool HasAnyMatchingGameplayTags(const FGameplayTagContainer& C) const; void GetOwnedGameplayTags(FGameplayTagContainer& Out) const; int32 GetTagCount(FGameplayTag T) const;
    void AbilityLocalInputPressed(int32 InputID); void AbilityLocalInputReleased(int32 InputID); TArray<FGameplayAbilitySpec>& GetActivatableAbilities(); FGameplayAbilitySpec* FindAbilitySpecFromClass(TSubclassOf<UGameplayAbility> C); FGameplayAbilitySpec* FindAbilitySpecFromHandle(FGameplayAbilitySpecHandle H);
    void SetReplicationMode(EGameplayEffectReplicationMode M); int32 HandleGameplayEvent(FGameplayTag T, const FGameplayEventData* P); void ExecuteGameplayCue(const FGameplayTag T, const FGameplayCueParameters& P); void AbilitySpecInputPressed(FGameplayAbilitySpec& S); void AbilitySpecInputReleased(FGameplayAbilitySpec& S);
    TMulticastDelegate<void(UGameplayAbility*)> AbilityActivatedCallbacks; TMulticastDelegate<void(UGameplayAbility*)> AbilityEndedCallbacks;
    TMulticastDelegate<void(const FGameplayTag, int32)>& RegisterGameplayTagEvent(FGameplayTag T, int Type = 0);
};
class IAbilitySystemInterface { public: virtual UAbilitySystemComponent* GetAbilitySystemComponent() const = 0; };
class UAbilitySystemInterface : public UInterface {};
class UAbilitySystemBlueprintLibrary : public UObject { public: static UAbilitySystemComponent* GetAbilitySystemComponent(AActor* A); static void SendGameplayEventToActor(AActor* A, FGameplayTag T, FGameplayEventData P); };
class UGameplayAbility : public UObject {
public:
    virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle H, const FGameplayAbilityActorInfo* I, const FGameplayTagContainer* Src = nullptr, const FGameplayTagContainer* Tgt = nullptr, FGameplayTagContainer* Fail = nullptr) const;
    virtual void ActivateAbility(const FGameplayAbilitySpecHandle H, const FGameplayAbilityActorInfo* I, const FGameplayAbilityActivationInfo A, const FGameplayEventData* E);
    virtual void EndAbility(const FGameplayAbilitySpecHandle H, const FGameplayAbilityActorInfo* I, const FGameplayAbilityActivationInfo A, bool bReplicate, bool bCancelled);
    virtual void InputReleased(const FGameplayAbilitySpecHandle H, const FGameplayAbilityActorInfo* I, const FGameplayAbilityActivationInfo A);
    bool CommitAbility(const FGameplayAbilitySpecHandle H, const FGameplayAbilityActorInfo* I, const FGameplayAbilityActivationInfo A, FGameplayTagContainer* Fail = nullptr); bool CommitAbilityCooldown(const FGameplayAbilitySpecHandle H, const FGameplayAbilityActorInfo* I, const FGameplayAbilityActivationInfo A, bool bForce, FGameplayTagContainer* Fail = nullptr);
    AActor* GetAvatarActorFromActorInfo() const; AActor* GetOwningActorFromActorInfo() const; UAbilitySystemComponent* GetAbilitySystemComponentFromActorInfo() const; const FGameplayAbilityActorInfo& GetActorInfo() const; ACharacter* GetCharacter_Dummy() const;
    FGameplayEffectSpecHandle MakeOutgoingGameplayEffectSpec(TSubclassOf<UGameplayEffect> C, float Level = 1.f) const; FActiveGameplayEffectHandle ApplyGameplayEffectSpecToOwner(const FGameplayAbilitySpecHandle H, const FGameplayAbilityActorInfo* I, const FGameplayAbilityActivationInfo A, const FGameplayEffectSpecHandle S) const;
    FGameplayAbilitySpecHandle GetCurrentAbilitySpecHandle() const; FGameplayAbilityActivationInfo GetCurrentActivationInfo() const; bool HasAuthority(const FGameplayAbilityActivationInfo* A) const; bool IsLocallyControlled() const;
    void K2_EndAbility(); void SetAssetTags(const FGameplayTagContainer& T);
    const FGameplayAbilityActorInfo* GetCurrentActorInfo() const; const FGameplayAbilityActorInfo* CurrentActorInfo = nullptr; virtual void OnGiveAbility(const FGameplayAbilityActorInfo* I, const FGameplayAbilitySpec& S);
    FGameplayTagContainer AbilityTags, ActivationOwnedTags, ActivationBlockedTags, CancelAbilitiesWithTag, BlockAbilitiesWithTag; TSubclassOf<UGameplayEffect> CostGameplayEffectClass; TSubclassOf<UGameplayEffect> CooldownGameplayEffectClass;
    EGameplayAbilityInstancingPolicy::Type InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor; EGameplayAbilityNetExecutionPolicy::Type NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
};
class UAbilityTask : public UObject { public: void ReadyForActivation(); void EndTask(); };
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FMontageWaitSimpleDelegate);
class UAbilityTask_PlayMontageAndWait : public UAbilityTask { public: static UAbilityTask_PlayMontageAndWait* CreatePlayMontageAndWaitProxy(UGameplayAbility* Owner, FName Task, UAnimMontage* M, float Rate = 1.f, FName Section = NAME_None, bool bStop = true, float RootMotionScale = 1.f, float Start = 0.f, bool bAllowInterrupt = false); FMontageWaitSimpleDelegate OnCompleted, OnBlendOut, OnInterrupted, OnCancelled; };
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FWaitDelayDelegate);
class UAbilityTask_WaitDelay : public UAbilityTask { public: static UAbilityTask_WaitDelay* WaitDelay(UGameplayAbility* Owner, float Time); FWaitDelayDelegate OnFinish; };
class AGameplayCueNotify_Actor : public AActor {}; class UGameplayCueNotify_Static : public UObject {};

// ---------- Niagara ----------
class UFXSystemAsset : public UObject {};
class UNiagaraSystem : public UFXSystemAsset {};
class UFXSystemComponent : public UPrimitiveComponent {};
class UNiagaraComponent : public UFXSystemComponent { public: void SetVariableFloat(FName N, float V); void SetVariableVec3(FName N, FVector V); void SetVariableLinearColor(FName N, const FLinearColor& V); void SetVariableInt(FName N, int32 V); void SetVariableBool(FName N, bool V); void SetVariablePosition(FName N, FVector V); void SetAsset(UNiagaraSystem* S, bool bReset = true); void Activate(bool bReset = false) override; void Deactivate() override; void DeactivateImmediate(); void ResetSystem(); void SetAutoDestroy(bool b); };
namespace ENCPoolMethod_ { }
enum class ENCPoolMethod : uint8 { None, AutoRelease, ManualRelease, ManualRelease_OnComplete, FreeInPool };
class UNiagaraFunctionLibrary : public UObject { public:
    static UNiagaraComponent* SpawnSystemAtLocation(const UObject* W, UNiagaraSystem* S, FVector L, FRotator R = FRotator(), FVector Scale = FVector(1, 1, 1), bool bAutoDestroy = true, bool bAutoActivate = true, ENCPoolMethod P = ENCPoolMethod::None, bool bPreCull = true);
    static UNiagaraComponent* SpawnSystemAttached(UNiagaraSystem* S, USceneComponent* C, FName Point, FVector L, FRotator R, EAttachLocation::Type T, bool bAutoDestroy, bool bAutoActivate = true, ENCPoolMethod P = ENCPoolMethod::None, bool bPreCull = true);
    static void SetNiagaraArrayVector(UNiagaraComponent* C, FName N, const TArray<FVector>& A); };

// ---------- editor and tools ----------
class UEditorUtilityWidget : public UUserWidget {};
class UEditorUtilityObject : public UObject {};
class UEditorActorSubsystem : public UObject { public: TArray<AActor*> GetAllLevelActors(); TArray<AActor*> GetSelectedLevelActors(); void SetSelectedLevelActors(const TArray<AActor*>& A); bool DestroyActor(AActor* A); };
class GEditor_t { public: template <typename T> T* GetEditorSubsystem(); };
extern GEditor_t* GEditor;
struct FAutomationTestBase { bool TestTrue(const FString& W, bool b); bool TestFalse(const FString& W, bool b); template <typename T> bool TestEqual(const FString& W, T a, T b); bool TestEqual(const FString& W, float a, float b, float Tol); bool TestNotNull(const FString& W, const void* p); bool TestNull(const FString& W, const void* p); void AddError(const FString& E); void AddInfo(const FString& I); bool TestNearlyEqual(const FString& W, double a, double b, double Tol = 1e-4); };
namespace EAutomationTestFlags_ { }
enum EAutomationTestFlags { EditorContext = 1, ClientContext = 2, ServerContext = 4, ProductFilter = 8, EngineFilter = 16, SmokeFilter = 32, ApplicationContextMask = 7 };
#define IMPLEMENT_SIMPLE_AUTOMATION_TEST(Cls, Name, Flags) struct Cls : FAutomationTestBase { bool RunTest(const FString& Parameters); }; static Cls Cls##Instance;
#define BEGIN_DEFINE_SPEC(Cls, Name, Flags) struct Cls : FAutomationTestBase { void Define(); void Describe(const FString& D, TFunction<void()> F); void It(const FString& D, TFunction<void()> F); void BeforeEach(TFunction<void()> F); void AfterEach(TFunction<void()> F);
#define END_DEFINE_SPEC(Cls) };
class AFunctionalTest : public AActor { public: virtual void StartTest(); void FinishTest(int Result, const FString& Msg); virtual void PrepareTest(); };
namespace EFunctionalTestResult { enum Type { Default, Invalid, Error, Running, Failed, Succeeded }; }
class IModuleInterface { public: virtual ~IModuleInterface() {} virtual void StartupModule(); virtual void ShutdownModule(); };
class FDefaultGameModuleImpl : public IModuleInterface {};
class FModuleManager { public: static FModuleManager& Get(); template <typename T> static T& LoadModuleChecked(FName N); bool IsModuleLoaded(FName N) const; };
struct FSlateApplication_t {};
class IConsoleVariable { public: virtual int32 GetInt() const = 0; virtual float GetFloat() const = 0; virtual void Set(const TCHAR* V, int Flags = 0) = 0; };
struct FAutoConsoleVariableRef { FAutoConsoleVariableRef(const TCHAR* N, int32& V, const TCHAR* Help, int Flags = 0); FAutoConsoleVariableRef(const TCHAR* N, float& V, const TCHAR* Help, int Flags = 0); FAutoConsoleVariableRef(const TCHAR* N, bool& V, const TCHAR* Help, int Flags = 0); };
template <typename T> struct TAutoConsoleVariable { TAutoConsoleVariable(const TCHAR* N, const T& D, const TCHAR* Help, int Flags = 0); T GetValueOnGameThread() const; };
struct FAutoConsoleCommand { FAutoConsoleCommand(const TCHAR* N, const TCHAR* Help, const TDelegate<void()>& D, int Flags = 0); FAutoConsoleCommand(const TCHAR* N, const TCHAR* Help, const TDelegate<void(const TArray<FString>&)>& D, int Flags = 0); };
using FConsoleCommandDelegate = TDelegate<void()>; using FConsoleCommandWithArgsDelegate = TDelegate<void(const TArray<FString>&)>;
enum EConsoleVariableFlags { ECVF_Default = 0, ECVF_Cheat = 1, ECVF_Scalability = 2 };
struct IConsoleManager { static IConsoleManager& Get(); IConsoleVariable* FindConsoleVariable(const TCHAR* N) const; };
class UCheatManager : public UObject { public: APlayerController* GetOuterAPlayerController() const; };
class AWorldPartitionHLOD_Dummy {};
class UDataLayerAsset : public UObject {};
class UDataLayerManager : public UObject { public: static UDataLayerManager* GetDataLayerManager(const UObject* W); bool SetDataLayerRuntimeState(const UDataLayerAsset* D, int State, bool bRecursive = false); };
enum class EDataLayerRuntimeState : uint8 { Unloaded, Loaded, Activated };
class ULevelStreaming : public UObject { public: void SetShouldBeLoaded(bool b); void SetShouldBeVisible(bool b); bool IsLevelLoaded() const; };
class ULevelStreamingDynamic : public ULevelStreaming { public: static ULevelStreamingDynamic* LoadLevelInstance(UWorld* W, FString Name, FVector L, FRotator R, bool& bOk, const FString& Override = FString()); };
class ULevelSequence : public UObject {};
struct FMovieSceneSequencePlaybackSettings { bool bAutoPlay = false; bool bDisableMovementInput = false; bool bDisableLookAtInput = false; bool bHidePlayer = false; bool bHideHud = false; struct { int32 Value = 0; } LoopCount; };
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMovieSceneSequencePlayerEvent);
class ULevelSequencePlayer : public UObject { public: static ULevelSequencePlayer* CreateLevelSequencePlayer(UObject* W, ULevelSequence* S, FMovieSceneSequencePlaybackSettings P, class ALevelSequenceActor*& Out); void Play(); void Stop(); void Pause(); void GoToEndAndStop(); bool IsPlaying() const; FOnMovieSceneSequencePlayerEvent OnFinished; void SetPlayRate(float R); };
class ALevelSequenceActor : public AActor { public: ULevelSequencePlayer* GetSequencePlayer() const; };

// ---------- profiling helpers (Sheet 10) ----------
using FConsoleCommandWithWorldAndArgsDelegate = TDelegate<void(const TArray<FString>&, UWorld*)>;
struct FAutoConsoleCommandWithWorldAndArgs { FAutoConsoleCommandWithWorldAndArgs(const TCHAR* N, const TCHAR* Help, const FConsoleCommandWithWorldAndArgsDelegate& D, int Flags = 0); };
#define TRACE_BOOKMARK(Fmt, ...) ((void)0)
class UGeneralProjectSettings : public UObject { public: FString CompanyName; FString ProjectName; FString ProjectVersion; FString Homepage; FString Description; };

// ---------- async (Sheet 3 addition) ----------
class UBlueprintAsyncActionBase : public UObject { public: virtual void Activate(); virtual void SetReadyToDestroy(); void RegisterWithGameInstance(const UObject* WorldContextObject); };
template <typename F> void ParallelFor(int32 Num, F&& Body) { for (int32 i = 0; i < Num; ++i) Body(i); }
template <typename T> struct TNumericLimits { static constexpr T Max() { return std::numeric_limits<T>::max(); } static constexpr T Lowest() { return std::numeric_limits<T>::lowest(); } };
template <typename T> std::remove_reference_t<T>&& MoveTemp(T&& V) { return static_cast<std::remove_reference_t<T>&&>(V); }

// ---------- Chaos Vehicles (Sheet 4 addition) ----------
struct FWheelStatus { bool bInContact = false; FVector ContactPoint; TWeakObjectPtr<UPhysicalMaterial> PhysMaterial; float NormalizedSuspensionLength = 0; float SpringForce = 0; float SlipAngle = 0; bool bIsSlipping = false; float SlipMagnitude = 0; bool bIsSkidding = false; float SkidMagnitude = 0; FVector SkidNormal; float DriveTorque = 0; float BrakeTorque = 0; bool bABSActivated = false; };
class UChaosVehicleMovementComponent : public UPawnMovementComponent { public: void SetThrottleInput(float V); void SetBrakeInput(float V); void SetSteeringInput(float V); void SetHandbrakeInput(bool b); void SetPitchInput(float V); void SetRollInput(float V); void SetYawInput(float V); float GetForwardSpeed() const; float GetForwardSpeedMPH() const; int32 GetCurrentGear() const; int32 GetTargetGear() const; void SetTargetGear(int32 G, bool bImmediate); bool GetUseAutoGears() const; void SetUseAutomaticGears(bool b); float GetEngineRotationSpeed() const; float GetEngineMaxRotationSpeed() const; bool bReverseAsBrake = true; float Mass = 1500.f; FVector CenterOfMassOverride; bool bEnableCenterOfMassOverride = false; };
class UChaosWheeledVehicleMovementComponent : public UChaosVehicleMovementComponent { public: int32 GetNumWheels() const; const FWheelStatus& GetWheelState(int32 WheelIndex) const; void SetWheelFrictionMultiplier(int32 WheelIndex, float Friction); void SetWheelHandbrakeTorque(int32 WheelIndex, float Torque); void SetMaxEngineTorque(float T); void SetDriveTorque(float T, int32 WheelIndex); void SetBrakeTorque(float T, int32 WheelIndex); };
class UChaosVehicleWheel : public UObject { public: float WheelRadius = 32.f; float WheelWidth = 20.f; float FrictionForceMultiplier = 2.f; bool bAffectedBySteering = false; bool bAffectedByHandbrake = false; float MaxSteerAngle = 50.f; };
class AWheeledVehiclePawn : public APawn { public: USkeletalMeshComponent* GetMesh() const; UChaosVehicleMovementComponent* GetVehicleMovementComponent() const; };

// ---------- physics play (Sheet 4 addition) ----------
class UPhysicsHandleComponent : public UActorComponent { public: void GrabComponentAtLocation(UPrimitiveComponent* C, FName Bone, FVector Loc); void GrabComponentAtLocationWithRotation(UPrimitiveComponent* C, FName Bone, FVector Loc, FRotator Rot); void ReleaseComponent(); UPrimitiveComponent* GetGrabbedComponent() const; void SetTargetLocation(FVector L); void SetTargetRotation(FRotator R); void SetTargetLocationAndRotation(FVector L, FRotator R); void SetLinearStiffness(float V); void SetLinearDamping(float V); void SetAngularStiffness(float V); void SetAngularDamping(float V); void SetInterpolationSpeed(float V); bool bRotationConstrained = true; };
enum EAngularConstraintMotion { ACM_Free, ACM_Limited, ACM_Locked };
enum ELinearConstraintMotion { LCM_Free, LCM_Limited, LCM_Locked };
class UPhysicsConstraintComponent : public USceneComponent { public: void SetConstrainedComponents(UPrimitiveComponent* A, FName BoneA, UPrimitiveComponent* B, FName BoneB); void SetAngularSwing1Limit(EAngularConstraintMotion M, float Deg); void SetAngularSwing2Limit(EAngularConstraintMotion M, float Deg); void SetAngularTwistLimit(EAngularConstraintMotion M, float Deg); void SetLinearXLimit(ELinearConstraintMotion M, float L); void SetLinearYLimit(ELinearConstraintMotion M, float L); void SetLinearZLimit(ELinearConstraintMotion M, float L); void SetDisableCollision(bool b); void BreakConstraint(); bool IsBroken(); void SetLinearBreakable(bool b, float Threshold); void SetAngularBreakable(bool b, float Threshold); };

// ---------- localisation (Sheet 7 addition) ----------
struct FFormatArgumentValue { FFormatArgumentValue(int32 V); FFormatArgumentValue(int64 V); FFormatArgumentValue(float V); FFormatArgumentValue(double V); FFormatArgumentValue(const FText& V); };
struct FFormatNamedArguments { void Add(const FString& Key, const FFormatArgumentValue& V); };
class FCulture { public: FString GetName() const; FString GetNativeName() const; FString GetDisplayName() const; FString GetTwoLetterISOLanguageName() const; };
using FCulturePtr = TSharedPtr<FCulture>; using FCultureRef = TSharedRef<FCulture>;
class FInternationalization { public: static FInternationalization& Get(); FCultureRef GetCurrentLanguage() const; FCultureRef GetCurrentCulture() const; FCultureRef GetDefaultLanguage() const; FCulturePtr GetCulture(const FString& Name); bool SetCurrentCulture(const FString& Name); };
enum class ELocalizationLoadFlags : uint8 { None = 0, Editor = 1, Game = 2, Engine = 4, Native = 8, Additional = 16 };
class FTextLocalizationManager { public: static FTextLocalizationManager& Get(); TArray<FString> GetLocalizedCultureNames(ELocalizationLoadFlags Flags) const; };
class UKismetInternationalizationLibrary : public UObject { public: static bool SetCurrentCulture(const FString& Culture, bool SaveToConfig = false); static FString GetCurrentCulture(); static bool SetCurrentLanguage(const FString& Culture, bool SaveToConfig = false); static FString GetCurrentLanguage(); static FString GetDefaultLanguage(); };

// ---------- scene capture (Sheet 8 addition) ----------
namespace ECameraProjectionMode { enum Type { Perspective, Orthographic }; }
enum ESceneCaptureSource { SCS_SceneColorHDR, SCS_SceneColorHDRNoAlpha, SCS_FinalColorLDR, SCS_SceneColorSceneDepth, SCS_SceneDepth, SCS_DeviceDepth, SCS_Normal, SCS_BaseColor, SCS_FinalColorHDR, SCS_FinalToneCurveHDR };
struct FEngineShowFlags { void SetFog(bool B); void SetDynamicShadows(bool B); void SetAtmosphere(bool B); void SetPostProcessing(bool B); void SetSkyLighting(bool B); };
class USceneCaptureComponent : public USceneComponent { public: bool bCaptureEveryFrame = true; bool bCaptureOnMovement = true; FEngineShowFlags ShowFlags; TArray<TWeakObjectPtr<AActor>> HiddenActors; TArray<TObjectPtr<AActor>> ShowOnlyActors; void HideActorComponents(AActor* A, bool bIncludeChildren = true); void ShowOnlyActorComponents(AActor* A, bool bIncludeChildren = true); };
class USceneCaptureComponent2D : public USceneCaptureComponent { public: TEnumAsByte<ECameraProjectionMode::Type> ProjectionType = ECameraProjectionMode::Perspective; float FOVAngle = 90; float OrthoWidth = 512; TObjectPtr<UTextureRenderTarget2D> TextureTarget; ESceneCaptureSource CaptureSource = SCS_SceneColorHDR; FPostProcessSettings PostProcessSettings; float PostProcessBlendWeight = 1; void CaptureScene(); };
