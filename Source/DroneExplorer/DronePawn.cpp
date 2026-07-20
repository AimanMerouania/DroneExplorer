// DronePawn.cpp - Implementation du drone volant

#include "DronePawn.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"

// ===================================================================
// Constructeur - Initialisation des composants
// ===================================================================

ADronePawn::ADronePawn()
{
	PrimaryActorTick.bCanEverTick = true;

	// --- Collision : sphere invisible servant de racine ---
	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	CollisionSphere->InitSphereRadius(50.0f);
	CollisionSphere->SetCollisionProfileName(TEXT("Pawn"));
	RootComponent = CollisionSphere;

	// --- Corps du drone : cube aplati ---
	DroneBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DroneBody"));
	DroneBody->SetupAttachment(RootComponent);
	DroneBody->SetCollisionProfileName(TEXT("NoCollision"));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(
		TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		DroneBody->SetStaticMesh(CubeMesh.Object);
		// Echelle aplatie : large et fin pour ressembler a un drone
		DroneBody->SetRelativeScale3D(FVector(0.8f, 0.8f, 0.15f));
	}

	// --- Helices : 4 cylindres positionnes aux coins ---
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(
		TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));

	for (int32 i = 0; i < 4; ++i)
	{
		const FName PropName(*FString::Printf(TEXT("Propeller_%d"), i));
		UStaticMeshComponent* Prop = CreateDefaultSubobject<UStaticMeshComponent>(PropName);
		Prop->SetupAttachment(DroneBody);
		Prop->SetCollisionProfileName(TEXT("NoCollision"));

		if (CylinderMesh.Succeeded())
		{
			Prop->SetStaticMesh(CylinderMesh.Object);
		}

		// Positionner chaque helice a 45, 135, 225, 315 degres
		const float AngleDeg = i * 90.0f + 45.0f;
		const float AngleRad = FMath::DegreesToRadians(AngleDeg);
		const float ArmLength = 55.0f;

		Prop->SetRelativeLocation(FVector(
			FMath::Cos(AngleRad) * ArmLength,
			FMath::Sin(AngleRad) * ArmLength,
			15.0f));
		// Disque plat pour simuler l'helice
		Prop->SetRelativeScale3D(FVector(0.25f, 0.25f, 0.01f));

		Propellers.Add(Prop);
	}

	// --- Camera : bras a ressort avec interpolation ---
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 350.0f;
	CameraBoom->SetRelativeRotation(FRotator(-25.0f, 0.0f, 0.0f));
	CameraBoom->bUsePawnControlRotation = true;
	// Lag de position et rotation pour un suivi fluide
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 8.0f;
	CameraBoom->bEnableCameraRotationLag = true;
	CameraBoom->CameraRotationLagSpeed = 12.0f;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);

	// --- Lumiere embarquee ---
	DroneLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("DroneLight"));
	DroneLight->SetupAttachment(DroneBody);
	DroneLight->SetRelativeLocation(FVector(0.0f, 0.0f, -20.0f));
	DroneLight->SetIntensity(5000.0f);
	DroneLight->SetAttenuationRadius(800.0f);
	DroneLight->SetLightColor(FLinearColor(0.9f, 0.95f, 1.0f));

	// --- Mouvement flottant ---
	MovementComponent = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("FloatingMovement"));
	MovementComponent->MaxSpeed = BaseSpeed;
	MovementComponent->Acceleration = 1500.0f;
	MovementComponent->Deceleration = 1200.0f;

	// Le yaw suit le controller pour la rotation souris
	bUseControllerRotationYaw = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
}

// ===================================================================
// Cycle de vie
// ===================================================================

void ADronePawn::BeginPlay()
{
	Super::BeginPlay();

	// Positionner le drone au-dessus du sol genere par le GameMode
	SetActorLocation(FVector(0.0f, 0.0f, 300.0f));

	UE_LOG(LogTemp, Log, TEXT("DronePawn: Pret au decollage !"));
}

void ADronePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateHoverEffect(DeltaTime);
	UpdateTiltEffect(DeltaTime);
	UpdatePropellers(DeltaTime);
}

// ===================================================================
// Enhanced Input - Configuration programmatique
// ===================================================================

void ADronePawn::InitializeInputActions()
{
	// Guard : n'initialiser qu'une seule fois
	if (bInputActionsReady)
	{
		return;
	}
	bInputActionsReady = true;

	// --- Creation des InputActions ---

	MoveAction = NewObject<UInputAction>(this, TEXT("IA_Move"));
	MoveAction->ValueType = EInputActionValueType::Axis2D;

	LookAction = NewObject<UInputAction>(this, TEXT("IA_Look"));
	LookAction->ValueType = EInputActionValueType::Axis2D;

	ElevateAction = NewObject<UInputAction>(this, TEXT("IA_Elevate"));
	ElevateAction->ValueType = EInputActionValueType::Axis1D;

	BoostAction = NewObject<UInputAction>(this, TEXT("IA_Boost"));
	BoostAction->ValueType = EInputActionValueType::Boolean;

	// --- Creation du MappingContext avec les touches associees ---

	DefaultMappingContext = NewObject<UInputMappingContext>(this, TEXT("IMC_Drone"));

	// W -> Avant (Y positif) : Swizzle pour mapper X vers Y
	{
		FEnhancedActionKeyMapping& Mapping = DefaultMappingContext->MapKey(MoveAction, EKeys::W);
		UInputModifierSwizzleAxis* Swizzle = NewObject<UInputModifierSwizzleAxis>(this);
		Swizzle->Order = EInputAxisSwizzle::YXZ;
		Mapping.Modifiers.Add(Swizzle);
	}
	// S -> Arriere (Y negatif) : Swizzle + Negate
	{
		FEnhancedActionKeyMapping& Mapping = DefaultMappingContext->MapKey(MoveAction, EKeys::S);
		UInputModifierSwizzleAxis* Swizzle = NewObject<UInputModifierSwizzleAxis>(this);
		Swizzle->Order = EInputAxisSwizzle::YXZ;
		Mapping.Modifiers.Add(Swizzle);
		UInputModifierNegate* Negate = NewObject<UInputModifierNegate>(this);
		Mapping.Modifiers.Add(Negate);
	}
	// D -> Droite (X positif) : aucun modificateur
	{
		DefaultMappingContext->MapKey(MoveAction, EKeys::D);
	}
	// A -> Gauche (X negatif) : Negate
	{
		FEnhancedActionKeyMapping& Mapping = DefaultMappingContext->MapKey(MoveAction, EKeys::A);
		UInputModifierNegate* Negate = NewObject<UInputModifierNegate>(this);
		Mapping.Modifiers.Add(Negate);
	}

	// Souris -> Regard (Axis2D brut)
	{
		DefaultMappingContext->MapKey(LookAction, EKeys::Mouse2D);
	}

	// Espace -> Monter (+1)
	{
		DefaultMappingContext->MapKey(ElevateAction, EKeys::SpaceBar);
	}
	// Ctrl gauche -> Descendre (-1)
	{
		FEnhancedActionKeyMapping& Mapping = DefaultMappingContext->MapKey(
			ElevateAction, EKeys::LeftControl);
		UInputModifierNegate* Negate = NewObject<UInputModifierNegate>(this);
		Mapping.Modifiers.Add(Negate);
	}

	// Shift gauche -> Boost
	{
		DefaultMappingContext->MapKey(BoostAction, EKeys::LeftShift);
	}

	UE_LOG(LogTemp, Log, TEXT("DronePawn: Input actions initialisees"));
}

void ADronePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// S'assurer que les actions existent avant de les lier
	InitializeInputActions();

	// Enregistrer le MappingContext aupres du sous-systeme Enhanced Input
	if (const APlayerController* PC = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
				ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(
					PC->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	// Lier les actions aux fonctions de rappel
	UEnhancedInputComponent* EIC = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);

	EIC->BindAction(MoveAction, ETriggerEvent::Triggered,
		this, &ADronePawn::OnMove);

	EIC->BindAction(LookAction, ETriggerEvent::Triggered,
		this, &ADronePawn::OnLook);

	EIC->BindAction(ElevateAction, ETriggerEvent::Triggered,
		this, &ADronePawn::OnElevate);

	EIC->BindAction(BoostAction, ETriggerEvent::Started,
		this, &ADronePawn::OnBoostStarted);

	EIC->BindAction(BoostAction, ETriggerEvent::Completed,
		this, &ADronePawn::OnBoostCompleted);
}

// ===================================================================
// Gestionnaires d'input
// ===================================================================

void ADronePawn::OnMove(const FInputActionValue& Value)
{
	const FVector2D Input = Value.Get<FVector2D>();

	// Calculer les directions avant/droite basees sur le yaw du controller
	const FRotator YawRotation(0.0f, GetControlRotation().Yaw, 0.0f);
	const FVector ForwardDir = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDir = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	// Combiner les axes pour obtenir la direction de deplacement
	const FVector Direction = ForwardDir * Input.Y + RightDir * Input.X;
	AddMovementInput(Direction, 1.0f);
}

void ADronePawn::OnLook(const FInputActionValue& Value)
{
	const FVector2D Input = Value.Get<FVector2D>();

	// Yaw : rotation horizontale (droite/gauche)
	AddControllerYawInput(Input.X * MouseSensitivity);
	// Pitch : rotation verticale (haut/bas, inverse pour un controle naturel)
	AddControllerPitchInput(-Input.Y * MouseSensitivity);
}

void ADronePawn::OnElevate(const FInputActionValue& Value)
{
	const float Input = Value.Get<float>();
	AddMovementInput(FVector::UpVector, Input);
}

void ADronePawn::OnBoostStarted(const FInputActionValue& Value)
{
	bIsBoosting = true;
	MovementComponent->MaxSpeed = BaseSpeed * BoostMultiplier;
}

void ADronePawn::OnBoostCompleted(const FInputActionValue& Value)
{
	bIsBoosting = false;
	MovementComponent->MaxSpeed = BaseSpeed;
}

// ===================================================================
// Effets visuels
// ===================================================================

void ADronePawn::UpdateHoverEffect(float DeltaTime)
{
	HoverTimer += DeltaTime;

	// Oscillation sinusoidale verticale du corps du drone
	const float Offset = FMath::Sin(HoverTimer * HoverFrequency * 2.0f * UE_PI) * HoverAmplitude;

	FVector BodyLocation = DroneBody->GetRelativeLocation();
	BodyLocation.Z = Offset;
	DroneBody->SetRelativeLocation(BodyLocation);
}

void ADronePawn::UpdateTiltEffect(float DeltaTime)
{
	// Convertir la velocite mondiale en espace local du drone
	const FVector Velocity = GetVelocity();
	const FVector LocalVelocity = GetActorTransform().InverseTransformVectorNoScale(Velocity);

	// Calculer l'inclinaison cible proportionnelle a la vitesse
	const float TargetPitch = FMath::Clamp(
		LocalVelocity.X / BaseSpeed, -1.0f, 1.0f) * MaxTiltAngle;
	const float TargetRoll = FMath::Clamp(
		-LocalVelocity.Y / BaseSpeed, -1.0f, 1.0f) * MaxTiltAngle;

	// Interpolation douce vers l'inclinaison cible
	const FRotator CurrentTilt = DroneBody->GetRelativeRotation();
	const FRotator DesiredTilt(TargetPitch, 0.0f, TargetRoll);
	const FRotator NewTilt = FMath::RInterpTo(
		CurrentTilt, DesiredTilt, DeltaTime, TiltInterpSpeed);

	DroneBody->SetRelativeRotation(NewTilt);
}

void ADronePawn::UpdatePropellers(float DeltaTime)
{
	for (UStaticMeshComponent* Prop : Propellers)
	{
		if (!Prop) continue;

		FRotator Rotation = Prop->GetRelativeRotation();
		Rotation.Yaw += PropellerSpeed * DeltaTime;
		Prop->SetRelativeRotation(Rotation);
	}
}
