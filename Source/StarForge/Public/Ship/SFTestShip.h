#pragma once

#include "CoreMinimal.h"
#include "FlightController.h"
#include "GameFramework/Actor.h"
#include "SFTestShip.generated.h"

class USFShipFrameComponent;
class USceneComponent;
class UStaticMeshComponent;
class UPointLightComponent;
class UBoxComponent;
class USFThrusterArrayComponent;
class USFPilotStationComponent;
class USFGunnerStationComponent;
class USFConsoleOperatorComponent;
class USFAutomationOperatorComponent;
class USFPursuitOperatorComponent;
class USFTurretComponent;
class USFWeaponComponent;
class USFDamageableComponent;
class USFDockingPortComponent;
class USFDockingComponent;
class USFInteriorVolumeComponent;
class ASFTargetDrone;

/**
 * Who mans this hull. Not a difficulty setting and not an AI flag: spec 4 says there is
 * no such thing as an AI ship, only a ship whose posts are held by automation. What this
 * actually decides is narrower: whether this hull answers the unnamed sf.* family, which
 * operators may take its posts, and whether undocking leaves its thrusters locked. Since
 * Parked the three no longer follow from one another (station-kit spec 7.6), so
 * ASFTestShip::BeginPlay tells the components each one separately before they begin play:
 * SetConsoleControlled (which also settles the console operator's seat), SetMayTakeSeat on
 * the automation and the pursuit, and USFDockingComponent::SetThrustersStayLocked. Beyond
 * the three, only the panel and sf.BindFrame ship read it, to find the player's ship, and
 * the log, which reports it and prints the Pursuit: line for an automated hull only.
 *
 * Every one of sf.ShipProfile, sf.Dock, sf.Intent.*, sf.ConsoleOperator, sf.AutomationOperator
 * and sf.AimAt was written when there was exactly one ship in the world, and each addresses
 * "the ship" rather than a ship. With two hulls answering them, one command moves both: the
 * dock edge fires on every component instance, and a person freeing his own gunner's seat
 * also stands down the pirate's. An Automated hull therefore answers none of them. It is not
 * deaf by accident -- its posts are held by automation by definition, and those variables are
 * the player's ship's debug switches.
 *
 * Named exceptions: sf.Shields, which every hull answers (see SFDamageableComponent.cpp), and
 * sf.PirateAI, which only an Automated hull answers, because only there does the pursuit
 * operator that reads it hold a seat (see SFPursuitOperatorComponent.cpp).
 */
UENUM()
enum class ESFShipCrewing : uint8
{
	PlayerShip,
	Automated,

	/**
	 * A hull standing docked at a port with nobody aboard (station-kit spec 7.6). No operator
	 * takes either post: until this value "does not answer sf.*" meant "automated", and the
	 * automation and the pursuit sat down on any such hull, so ASFTestShip::BeginPlay now tells
	 * each of them whether it may sit (SetMayTakeSeat). Once it has docked, its thrusters stay
	 * locked for the rest of its life: LetGo, the only thing that clears the docking lock,
	 * leaves it on.
	 *
	 * It answers none of the unnamed sf.* family, and of the named ones only sf.Shields, which
	 * every hull answers, changes what it does. The instruments that act on every hull,
	 * sf.FlightLog among them, reach it as they reach an automated one. Appended, so the first
	 * two keep their numbers.
	 */
	Parked
};

/**
 * Throwaway measurement rig: a boxed room that flies a scripted manoeuvre at
 * the design's speed and rotation ceilings.
 *
 * Motion is driven by commanding the hull body's velocity every tick rather
 * than by integrating forces, so the manoeuvre stays the exact repeatable
 * worst case checkpoint 1 was measured against. The transform now comes from
 * Chaos rather than from setting it directly, which is the one variable this
 * task changes.
 */
UCLASS()
class STARFORGE_API ASFTestShip : public AActor
{
	GENERATED_BODY()

public:
	ASFTestShip();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** Boost ceiling from the design, converted to Unreal units: 400 m/s. */
	UPROPERTY(EditAnywhere, Category = "StarForge|Profile")
	double PeakSpeedCms = 40000.0;

	/** Pitch and yaw ceiling from the design. */
	UPROPERTY(EditAnywhere, Category = "StarForge|Profile")
	double PeakPitchYawRateDegPerSec = 120.0;

	/** Roll ceiling from the design. */
	UPROPERTY(EditAnywhere, Category = "StarForge|Profile")
	double PeakRollRateDegPerSec = 180.0;

	/** Seconds for one full sweep of the manoeuvre profile. */
	UPROPERTY(EditAnywhere, Category = "StarForge|Profile")
	double ProfilePeriodSeconds = 8.0;

	/**
	 * Interior half-extent in centimetres, measured from the pivot.
	 *
	 * Read-only on purpose. The six hull panels bake their transforms from this
	 * value in the constructor, while the spawn point recomputes from it on every
	 * call. Editing it on a placed instance would move the spawn without moving
	 * the walls, leaving the occupant inside a plate with no error raised. Change
	 * the default here in C++ instead.
	 */
	UPROPERTY(VisibleAnywhere, Category = "StarForge|Profile")
	double InteriorHalfExtentCm = 400.0;

	/**
	 * Read at BeginPlay, where it is handed to the posts and the docking component, and read
	 * again every frame by the scripted profile. A hull spawned into a running world must
	 * have it set between SpawnActorDeferred and FinishSpawning: set after SpawnActor, the
	 * components have already begun play on the old value while the profile follows the new
	 * one, and the hull is half deaf.
	 */
	UPROPERTY(EditAnywhere, Category = "StarForge|Crewing")
	ESFShipCrewing Crewing = ESFShipCrewing::PlayerShip;

	/**
	 * Whether this hull spawns the orbiting drone its gunner's automation tracks.
	 *
	 * True on the spike and loop rigs, where the drone is the only target the rig gives the
	 * automation. False on the combat rig, where the thing to aim at is the other ship: two hulls
	 * each spawning their own drone would give the combat rig two targets nobody asked for, and
	 * each automation would track its own rather than the enemy. On the place rig the place decides
	 * for the player's ship (FSFShipStart::bTargetDrone): true by default, false on the places with
	 * a kit station, where, with the ship docked at a berth, the drone's 30 m orbit runs through the
	 * station.
	 */
	UPROPERTY(EditAnywhere, Category = "StarForge|Crewing")
	bool bSpawnTargetDrone = true;

	/**
	 * Whether the gunner's trigger reaches the muzzle.
	 *
	 * False by default, and that is what keeps both existing rigs silent: the automation holds
	 * the trigger whenever it has a target, so with a muzzle on the barrel they would otherwise
	 * open fire on the drone five times a second, and no figure recorded on them was taken with
	 * shots in the air. A hull that answers the console still fires on sf.Fire 1 whatever this
	 * says, as long as an operator holds the gunner's post (USFWeaponComponent::ApplyTrigger).
	 * The combat rig sets it on the pirate and leaves the player's ship holding fire until sf.Fire 1.
	 *
	 * Handed to the weapon before Super::BeginPlay, like Crewing, and for the same reason.
	 */
	UPROPERTY(EditAnywhere, Category = "StarForge|Crewing")
	bool bWeaponsFree = false;

	ESFShipCrewing GetCrewing() const { return Crewing; }

	USFAutomationOperatorComponent* GetAutomationOperator() const { return AutomationOperator; }

	USFConsoleOperatorComponent* GetConsoleOperator() const { return ConsoleOperator; }

	/** Holds the pilot's post on an Automated hull; inert on any other. */
	USFPursuitOperatorComponent* GetPursuitOperator() const { return PursuitOperator; }

	USFShipFrameComponent* GetFrameComponent() const { return Frame; }

	/** The simulated body: the thruster array applies its wrench to this. */
	UBoxComponent* GetHull() const { return Hull; }

	USFThrusterArrayComponent* GetThrusters() const { return Thrusters; }

	USFPilotStationComponent* GetPilotStation() const { return PilotStation; }

	USFGunnerStationComponent* GetGunnerStation() const { return GunnerStation; }

	USFTurretComponent* GetTurret() const { return Turret; }

	/** The muzzle, at the tip of the barrel the turret turns. */
	USFWeaponComponent* GetWeapon() const { return Weapon; }

	/** Shield faces and hull strength: what a hit on this hull spends. */
	USFDamageableComponent* GetDamageable() const { return Damageable; }

	/** The ship's half of the airlock. Its +X points out through the hatch. */
	USFDockingPortComponent* GetDockingPort() const { return DockingPort; }

	/** Docking lives on the moving side. The station has a port and no mechanism. */
	USFDockingComponent* GetDocking() const { return Docking; }

	/** The cabin as a volume. Whoever walks in rides this ship's frame. */
	USFInteriorVolumeComponent* GetInterior() const { return Interior; }

	/** What the gunner post's automation tracks. Spawned by BeginPlay; null if that failed. */
	ASFTargetDrone* GetTargetDrone() const { return TargetDrone; }

	/** Where a passenger should be placed so he starts standing on the floor. */
	FVector GetInteriorSpawnWorldLocation() const;

	/** This tick's linear speed in m/s, so the readout shows where in the profile we are. */
	double GetSpeedMetersPerSec() const { return PreviousVelocityCms.Size() / 100.0; }

private:
	/** Repeats the checkpoint manoeuvre by commanding velocities directly. */
	void TickScriptedProfile();

	/**
	 * Writes the flight readout to the log, behind sf.FlightLog.
	 *
	 * The on-screen block is for flying by; this is for reading afterwards. The
	 * drift gauge learned the same lesson the hard way -- a figure transcribed from
	 * a screen is a figure nobody can check later, and the defect that made every
	 * duration double was found by comparing logged timestamps, not by looking.
	 */
	void LogFlightState(double DeltaSeconds);

	/** Seconds since the last flight log line; only meaningful while sf.FlightLog is on. */
	double SecondsSinceFlightLog = 0.0;

	/** Builds floor and four walls out of engine cubes, so the rig needs no content. */
	UStaticMeshComponent* AddBoxPanel(FName Name, const FVector& RelativeLocation, const FVector& RelativeScale);

	/**
	 * Attaches an already-resolved shape to Hull with no collision, so it rides the
	 * ship purely as a visual orientation cue and cannot interfere with the walk test
	 * or the drift measurement. The mesh is resolved by the caller via a static
	 * ConstructorHelpers::FObjectFinder, same as the hull panels, because each marker
	 * needs a different asset and a single shared finder cannot serve more than one path.
	 */
	UStaticMeshComponent* AddOrientationMarker(
		FName Name, UStaticMesh* Mesh, const FVector& RelativeLocation, double UniformScale);

	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<UBoxComponent> Hull;

	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<USFShipFrameComponent> Frame;

	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<USFThrusterArrayComponent> Thrusters;

	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<USFPilotStationComponent> PilotStation;

	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<USFGunnerStationComponent> GunnerStation;

	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<USFConsoleOperatorComponent> ConsoleOperator;

	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<USFAutomationOperatorComponent> AutomationOperator;

	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<USFPursuitOperatorComponent> PursuitOperator;

	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<USFTurretComponent> Turret;

	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<USFDockingPortComponent> DockingPort;

	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<USFDockingComponent> Docking;

	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<USFInteriorVolumeComponent> Interior;

	/** The pivot the turret turns; the cone below is attached to it. */
	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<USceneComponent> TurretBarrel;

	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<UStaticMeshComponent> TurretBarrelMesh;

	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<USFWeaponComponent> Weapon;

	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<USFDamageableComponent> Damageable;

	/**
	 * Lights the interior from the room's centre so the walk test is visible at all.
	 * Attached to Hull, so it travels and rotates with the ship like everything else
	 * on board.
	 */
	UPROPERTY(VisibleAnywhere, Category = "StarForge")
	TObjectPtr<UPointLightComponent> InteriorLight;

	UPROPERTY()
	TObjectPtr<ASFTargetDrone> TargetDrone;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Panels;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> OrientationMarkers;

	double ElapsedSeconds = 0.0;
	FVector PreviousVelocityCms = FVector::ZeroVector;
};
