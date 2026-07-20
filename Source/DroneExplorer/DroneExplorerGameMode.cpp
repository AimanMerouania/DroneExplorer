// DroneExplorerGameMode.cpp - Implementation du GameMode et generation d'environnement

#include "DroneExplorerGameMode.h"
#include "DronePawn.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"

// ===================================================================
// Constructeur
// ===================================================================

ADroneExplorerGameMode::ADroneExplorerGameMode()
{
	// Le DronePawn est automatiquement utilise pour le joueur
	DefaultPawnClass = ADronePawn::StaticClass();
}

// ===================================================================
// Demarrage du jeu
// ===================================================================

void ADroneExplorerGameMode::StartPlay()
{
	Super::StartPlay();
	GenerateEnvironment();
}

// ===================================================================
// Generation procedurale de l'environnement
// ===================================================================

void ADroneExplorerGameMode::GenerateEnvironment()
{
	UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(
		nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));

	if (!CubeMesh)
	{
		UE_LOG(LogTemp, Warning,
			TEXT("GameMode: Impossible de charger le mesh cube. "
			     "Environnement non genere."));
		return;
	}

	// ---- Sol : grand cube aplati ----
	SpawnMeshActor(CubeMesh,
		FVector(0.0f, 0.0f, -55.0f),
		FRotator::ZeroRotator,
		FVector(200.0f, 200.0f, 1.0f));

	// ---- Obstacles : batiments de tailles variees ----
	// Tour haute
	SpawnMeshActor(CubeMesh,
		FVector(1500.0f, 0.0f, 200.0f),
		FRotator::ZeroRotator,
		FVector(3.0f, 3.0f, 4.0f));

	// Batiment large et bas
	SpawnMeshActor(CubeMesh,
		FVector(-1000.0f, 800.0f, 100.0f),
		FRotator::ZeroRotator,
		FVector(4.0f, 4.0f, 2.0f));

	// Colonne etroite
	SpawnMeshActor(CubeMesh,
		FVector(500.0f, -1200.0f, 250.0f),
		FRotator::ZeroRotator,
		FVector(2.0f, 2.0f, 5.0f));

	// Gratte-ciel fin
	SpawnMeshActor(CubeMesh,
		FVector(-500.0f, -600.0f, 350.0f),
		FRotator::ZeroRotator,
		FVector(1.5f, 1.5f, 7.0f));

	// Batiment pivote
	SpawnMeshActor(CubeMesh,
		FVector(2000.0f, 1500.0f, 150.0f),
		FRotator(0.0f, 30.0f, 0.0f),
		FVector(3.0f, 2.0f, 3.0f));

	// Mur long
	SpawnMeshActor(CubeMesh,
		FVector(-1800.0f, -1200.0f, 100.0f),
		FRotator(0.0f, -15.0f, 0.0f),
		FVector(5.0f, 2.0f, 2.0f));

	// Tour lointaine
	SpawnMeshActor(CubeMesh,
		FVector(800.0f, 2000.0f, 400.0f),
		FRotator::ZeroRotator,
		FVector(2.0f, 2.0f, 8.0f));

	// Plateforme basse
	SpawnMeshActor(CubeMesh,
		FVector(-300.0f, 1800.0f, 25.0f),
		FRotator(0.0f, 45.0f, 0.0f),
		FVector(3.0f, 3.0f, 0.5f));

	// Rampe (cube incline)
	SpawnMeshActor(CubeMesh,
		FVector(0.0f, -800.0f, 50.0f),
		FRotator(15.0f, 0.0f, 0.0f),
		FVector(4.0f, 2.0f, 0.2f));

	UE_LOG(LogTemp, Log,
		TEXT("GameMode: Environnement procedural genere (10 elements)"));
}

AActor* ADroneExplorerGameMode::SpawnMeshActor(
	UStaticMesh* Mesh,
	const FVector& Location,
	const FRotator& Rotation,
	const FVector& Scale)
{
	UWorld* World = GetWorld();
	if (!World || !Mesh)
	{
		return nullptr;
	}

	// Creer un acteur de base
	AActor* Actor = World->SpawnActor<AActor>(
		AActor::StaticClass(), FTransform(Rotation, Location));
	if (!Actor)
	{
		return nullptr;
	}

	// Ajouter un composant mesh statique avec collision
	UStaticMeshComponent* MeshComp = NewObject<UStaticMeshComponent>(
		Actor, UStaticMeshComponent::StaticClass());
	MeshComp->SetStaticMesh(Mesh);
	MeshComp->SetCollisionProfileName(TEXT("BlockAll"));
	Actor->SetRootComponent(MeshComp);
	MeshComp->RegisterComponent();

	// Appliquer l'echelle apres l'enregistrement du composant
	Actor->SetActorScale3D(Scale);

	return Actor;
}
