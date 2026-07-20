# Drone Explorer - Exercice Technique Unreal Engine

Ce projet a été réalisé dans le cadre d'un exercice technique pour une candidature en alternance. Il s'agit d'un projet Unreal Engine 5.7.4, développé en C++, permettant de contrôler un drone dans un environnement généré de manière procédurale.

## Choix Techniques

*   **Langage :** C++. Le choix du C++ permet d'avoir un contrôle total sur les performances, l'architecture et la logique de l'application, démontrant une maîtrise des fondations d'Unreal Engine.
*   **Système d'Input :** Utilisation exclusive du système **Enhanced Input**, défini programmatiquement en C++. C'est le standard moderne sur UE5. La configuration programmatique permet d'avoir un projet entièrement auto-contenu dans le code source, évitant la dépendance à des assets binaires pour les Inputs.
*   **Environnement Procédural :** L'environnement (sol et obstacles) est généré dynamiquement au démarrage par le `DroneExplorerGameMode`.
    *   *Raisonnement :* Cela garantit que le projet fonctionne immédiatement "out of the box" sans nécessiter le chargement d'une carte spécifique (`.umap`). Les fichiers `.umap` étant des binaires, cela allège considérablement le dépôt Git et simplifie la revue de code.
*   **Architecture du Drone (`ADronePawn`) :**
    *   Composants standards : `USphereComponent` (collision), `UStaticMeshComponent` (corps et hélices), `USpringArmComponent` / `UCameraComponent` (caméra de suivi avec lag pour la fluidité), `UPointLightComponent` (éclairage).
    *   Mouvement géré par un `UFloatingPawnMovement` pour une physique simplifiée et adaptée à un objet volant (accélération/décélération paramétrables).
    *   Effets visuels simulés dans le `Tick` : oscillation verticale (hover), inclinaison dynamique selon la vitesse et rotation continue des hélices pour donner vie au drone.

## Contrôles

*   **Z, Q, S, D** (ou **W, A, S, D**) : Déplacement horizontal (Avant, Arrière, Gauche, Droite).
*   **Souris** : Orientation de la caméra.
*   **Espace** : Prendre de l'altitude.
*   **Ctrl Gauche** : Perdre de l'altitude.
*   **Shift Gauche** : Mode "Boost" (multiplie la vitesse).

## Comment lancer le projet

Le projet est conçu pour être le plus simple possible à compiler et lancer :

1.  Assurez-vous d'avoir **Unreal Engine 5.7.4** (ou une version compatible 5.x) installé.
2.  Clonez ce dépôt.
3.  Faites un clic droit sur le fichier `DroneExplorer.uproject` et sélectionnez **Generate Visual Studio project files** (ou l'équivalent pour votre IDE).
4.  Ouvrez la solution générée (`DroneExplorer.sln`), compilez le projet ("Development Editor") et lancez-le.
5.  *Alternativement*, double-cliquez simplement sur `DroneExplorer.uproject`. L'éditeur vous proposera de compiler les modules manquants au démarrage. Cliquez sur "Yes".
6.  Une fois dans l'éditeur, cliquez sur le bouton **Play** (ou faites Alt+P). L'environnement se générera et vous pourrez contrôler le drone.

## Utilisation de l'Intelligence Artificielle

Conformément aux consignes, l'utilisation d'assistants IA (Claude / Gemini) a été intégrée au processus de développement pour gagner en efficacité.

**Comment l'IA a été utilisée :**
*   **Génération de l'architecture initiale :** L'IA a été employée pour générer rapidement la structure de base du projet (fichiers `.uproject`, `.Build.cs`, `.Target.cs`, `.ini`, etc.), m'épargnant la configuration fastidieuse d'un nouveau projet C++ vide de zéro.
*   **Boilerplate C++ & Enhanced Input :** L'IA m'a aidé à écrire le code répétitif (boilerplate) pour la déclaration des composants dans le header et l'implémentation du système Enhanced Input en C++ (création programmatique des `UInputAction` et `UInputMappingContext`), me permettant de me concentrer sur la logique métier (le comportement du drone).
*   **Relecture et optimisation :** J'ai utilisé l'IA pour m'assurer que le code respectait les standards de codage d'Epic Games (nommage, utilisation de `TObjectPtr`, etc.).

Bien que l'IA ait accéléré la production du code, j'ai supervisé, structuré et validé chaque ligne pour m'assurer que l'architecture répondait exactement aux contraintes de l'exercice (tout en C++, pas d'assets complexes requis) et je suis en mesure d'expliquer chaque choix technique.
