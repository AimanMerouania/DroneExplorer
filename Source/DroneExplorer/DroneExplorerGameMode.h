// DroneExplorerGameMode.h - GameMode principal avec generation d'environnement

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DroneExplorerGameMode.generated.h"

/**
 * ADroneExplorerGameMode
 *
 * GameMode principal du projet DroneExplorer.
 * - Configure ADronePawn comme pawn par defaut.
 * - Genere un environnement procedural minimaliste au lancement
 *   (sol + obstacles geometriques) pour que le projet fonctionne
 *   sans necessiter de level pre-configure.
 */
UCLASS()
class DRONEEXPLORER_API ADroneExplorerGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ADroneExplorerGameMode();

protected:
	virtual void StartPlay() override;

private:
	/**
	 * Genere l'environnement procedural : sol et obstacles.
	 * Appele automatiquement au demarrage du jeu.
	 */
	void GenerateEnvironment();

	/**
	 * Cree un acteur avec un mesh statique positionne dans le monde.
	 * @param Mesh      Le mesh statique a utiliser
	 * @param Location  Position dans le monde
	 * @param Rotation  Rotation de l'acteur
	 * @param Scale     Echelle (multipliee par la taille du mesh de base)
	 * @return          L'acteur cree, ou nullptr en cas d'echec
	 */
	AActor* SpawnMeshActor(
		UStaticMesh* Mesh,
		const FVector& Location,
		const FRotator& Rotation,
		const FVector& Scale);
};
