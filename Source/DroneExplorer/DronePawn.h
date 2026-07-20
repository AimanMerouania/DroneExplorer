// DronePawn.h - Pawn representant un drone volant controlable par le joueur

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"
#include "DronePawn.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class USpringArmComponent;
class UCameraComponent;
class UFloatingPawnMovement;
class UPointLightComponent;
class UInputAction;
class UInputMappingContext;

/**
 * ADronePawn
 *
 * Pawn volant simulant un drone quadrirotor.
 * Utilise le systeme Enhanced Input pour les controles :
 *   WASD    : deplacement horizontal
 *   Souris  : orientation de la camera
 *   Espace  : montee
 *   Ctrl    : descente
 *   Shift   : acceleration (boost)
 *
 * Effets visuels :
 *   - Flottement (bobbing) sinusoidal
 *   - Inclinaison dynamique selon la direction du deplacement
 *   - Helices en rotation
 *   - Lumiere embarquee
 */
UCLASS()
class DRONEEXPLORER_API ADronePawn : public APawn
{
	GENERATED_BODY()

public:
	ADronePawn();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
	// ==================== Composants ====================

	/** Sphere de collision (composant racine) */
	UPROPERTY(VisibleAnywhere, Category = "Drone|Composants")
	TObjectPtr<USphereComponent> CollisionSphere;

	/** Corps du drone (mesh cube aplati) */
	UPROPERTY(VisibleAnywhere, Category = "Drone|Composants")
	TObjectPtr<UStaticMeshComponent> DroneBody;

	/** Helices visuelles (4 disques rotatifs) */
	UPROPERTY(VisibleAnywhere, Category = "Drone|Composants")
	TArray<TObjectPtr<UStaticMeshComponent>> Propellers;

	/** Bras de camera avec interpolation */
	UPROPERTY(VisibleAnywhere, Category = "Drone|Composants")
	TObjectPtr<USpringArmComponent> CameraBoom;

	/** Camera de suivi */
	UPROPERTY(VisibleAnywhere, Category = "Drone|Composants")
	TObjectPtr<UCameraComponent> FollowCamera;

	/** Composant de mouvement flottant (acceleration/deceleration) */
	UPROPERTY(VisibleAnywhere, Category = "Drone|Composants")
	TObjectPtr<UFloatingPawnMovement> MovementComponent;

	/** Lumiere embarquee sur le drone */
	UPROPERTY(VisibleAnywhere, Category = "Drone|Composants")
	TObjectPtr<UPointLightComponent> DroneLight;

	// ==================== Enhanced Input ====================

	UPROPERTY()
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY()
	TObjectPtr<UInputAction> MoveAction;       // Axis2D : WASD

	UPROPERTY()
	TObjectPtr<UInputAction> LookAction;       // Axis2D : Souris

	UPROPERTY()
	TObjectPtr<UInputAction> ElevateAction;    // Axis1D : Espace / Ctrl

	UPROPERTY()
	TObjectPtr<UInputAction> BoostAction;      // Bool   : Shift

	/**
	 * Cree les InputActions et le MappingContext de maniere programmatique.
	 * Appele une seule fois grace au guard bInputActionsReady.
	 */
	void InitializeInputActions();
	bool bInputActionsReady = false;

	// ==================== Parametres de vol ====================

	/** Vitesse de deplacement de base (unites/s) */
	UPROPERTY(EditAnywhere, Category = "Drone|Vol")
	float BaseSpeed = 800.0f;

	/** Multiplicateur de vitesse en mode boost */
	UPROPERTY(EditAnywhere, Category = "Drone|Vol")
	float BoostMultiplier = 2.5f;

	/** Sensibilite de la souris */
	UPROPERTY(EditAnywhere, Category = "Drone|Vol")
	float MouseSensitivity = 1.0f;

	// ==================== Parametres d'effets visuels ====================

	/** Amplitude du flottement vertical (unites) */
	UPROPERTY(EditAnywhere, Category = "Drone|Effets")
	float HoverAmplitude = 8.0f;

	/** Frequence du flottement (Hz) */
	UPROPERTY(EditAnywhere, Category = "Drone|Effets")
	float HoverFrequency = 1.5f;

	/** Angle maximal d'inclinaison (degres) */
	UPROPERTY(EditAnywhere, Category = "Drone|Effets")
	float MaxTiltAngle = 15.0f;

	/** Vitesse d'interpolation de l'inclinaison */
	UPROPERTY(EditAnywhere, Category = "Drone|Effets")
	float TiltInterpSpeed = 5.0f;

	/** Vitesse de rotation des helices (degres/s) */
	UPROPERTY(EditAnywhere, Category = "Drone|Effets")
	float PropellerSpeed = 2000.0f;

	// ==================== Etat interne ====================

	bool bIsBoosting = false;
	float HoverTimer = 0.0f;

	// ==================== Gestionnaires d'input ====================

	void OnMove(const FInputActionValue& Value);
	void OnLook(const FInputActionValue& Value);
	void OnElevate(const FInputActionValue& Value);
	void OnBoostStarted(const FInputActionValue& Value);
	void OnBoostCompleted(const FInputActionValue& Value);

	// ==================== Mise a jour des effets visuels ====================

	/** Applique le flottement sinusoidal au corps du drone */
	void UpdateHoverEffect(float DeltaTime);

	/** Incline le drone dans la direction du mouvement */
	void UpdateTiltEffect(float DeltaTime);

	/** Fait tourner les helices */
	void UpdatePropellers(float DeltaTime);
};
