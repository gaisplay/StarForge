#include "Misc/AutomationTest.h"
#include "DockingMath.h"

#include <cmath>
#include <limits>

namespace
{
namespace PortSelectionTests
{
	constexpr double NaN = std::numeric_limits<double>::quiet_NaN();

	StarForge::Docking::FPortCandidate At(const FVector& Location, bool bOccupied = false)
	{
		StarForge::Docking::FPortCandidate Candidate;
		Candidate.PortWorld = FTransform(Location);
		Candidate.bOccupied = bOccupied;
		return Candidate;
	}

	const FTransform FromOrigin(FVector::ZeroVector);

	// One radian about a skew axis. Against a square request its turn, CanDock's forward and up angles, and
	// their sum and difference read 1.00, 2.18, 0.58, 2.76 and 1.60 rad, where a square port reads 0, pi, 0,
	// pi and pi: a choice that weighs any of them tells the two apart.
	FQuat Turn()
	{
		return FQuat(FVector(1.0, 2.0, 3.0).GetSafeNormal(), 1.0);
	}

	struct FBadRotation
	{
		FQuat Rotation;
		const TCHAR* Name;
	};

	// One component not finite at a time: NaN in each of the four, and an infinity in each.
	TArray<FBadRotation> OneComponentBad()
	{
		const double Inf = std::numeric_limits<double>::infinity();
		return {
			{ FQuat(NaN, 0.0, 0.0, 1.0), TEXT("X NaN") }, { FQuat(0.0, NaN, 0.0, 1.0), TEXT("Y NaN") },
			{ FQuat(0.0, 0.0, NaN, 1.0), TEXT("Z NaN") }, { FQuat(0.0, 0.0, 0.0, NaN), TEXT("W NaN") },
			{ FQuat(Inf, 0.0, 0.0, 1.0), TEXT("X infinite") }, { FQuat(0.0, Inf, 0.0, 1.0), TEXT("Y infinite") },
			{ FQuat(0.0, 0.0, Inf, 1.0), TEXT("Z infinite") }, { FQuat(0.0, 0.0, 0.0, Inf), TEXT("W infinite") } };
	}

	struct FBadOrigin
	{
		FVector Origin;
		const TCHAR* Name;
	};

	// An origin not finite in one component at a time: NaN in each of the three, and an infinity in each.
	TArray<FBadOrigin> OneComponentBadOrigin()
	{
		const double Inf = std::numeric_limits<double>::infinity();
		return {
			{ FVector(NaN, 0.0, 0.0), TEXT("X NaN") }, { FVector(0.0, NaN, 0.0), TEXT("Y NaN") }, { FVector(0.0, 0.0, NaN), TEXT("Z NaN") },
			{ FVector(Inf, 0.0, 0.0), TEXT("X infinite") }, { FVector(0.0, Inf, 0.0), TEXT("Y infinite") },
			{ FVector(0.0, 0.0, Inf), TEXT("Z infinite") } };
	}

	// Six ports. The nearest, at (6, 1, 1), sqrt 38 = 6.16 m, and the next, at (6.5, 1, 1), 6.65 m, lie off every
	// axis; then (4, 4, 4) at 6.93 m and one port 7 m out along each axis. In each of eight other measures -- X, Y or
	// Z alone, the distance in XY, XZ or YZ, the sum of the components and the largest one -- some third port is
	// strictly nearer than both, so a choice or a runner-up taken by any of those names another port.
	TArray<StarForge::Docking::FPortCandidate> OffAxisField()
	{
		return { At(FVector(0.0, 0.0, 7.0)), At(FVector(4.0, 4.0, 4.0)), At(FVector(6.0, 1.0, 1.0)),
			At(FVector(0.0, 7.0, 0.0)), At(FVector(6.5, 1.0, 1.0)), At(FVector(7.0, 0.0, 0.0)) };
	}
}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDockingNearestFreePortPicksTheNearestTest,
	"StarForge.Core.Docking.NearestFreePortPicksTheNearest",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)

bool FDockingNearestFreePortPicksTheNearestTest::RunTest(const FString& Parameters)
{
	using namespace PortSelectionTests;
	// The near one second in the array, so an answer of "always the first" fails too.
	const StarForge::Docking::FPortChoice Choice = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(60.0, 0.0, 0.0)), At(FVector(5.0, 0.0, 0.0)) });
	TestTrue(TEXT("a port is chosen"), Choice.Refusal == StarForge::Docking::EPortRefusal::None);
	TestEqual(TEXT("the one at 5 m"), Choice.ChosenIndex, 1);
	TestTrue(TEXT("at 5 m"), FMath::IsNearlyEqual(Choice.ChosenDistance, 5.0, 1e-12));
	TestEqual(TEXT("runner-up: the one at 60 m, before the chosen in the array"), Choice.RunnerUpIndex, 0);
	// The array holds the chosen one's and the runner-up's distances too, not only the held ones': a line that
	// prints from it must find them there.
	TestTrue(TEXT("the chosen one's and the runner-up's distances in the array: 5 m and 60 m"),
		Choice.Distances.Num() == 2 && FMath::IsNearlyEqual(Choice.Distances[1], 5.0, 1e-12)
		&& FMath::IsNearlyEqual(Choice.Distances[0], 60.0, 1e-12));

	// By the origins alone, however each port is turned: the angles are CanDock's business for the port
	// chosen. The far port one representable step further than the near one, and the turns swapped between
	// two calls, one port square and the other given Turn(): a choice that weighs any of the angles Turn()
	// separates picks the far port in one of the two calls.
	for (int32 Swap = 0; Swap < 2; ++Swap)
	{
		StarForge::Docking::FPortCandidate Far;
		Far.PortWorld = FTransform(Swap == 0 ? FQuat::Identity : Turn(), FVector(std::nextafter(5.0, 6.0), 0.0, 0.0));
		StarForge::Docking::FPortCandidate Near;
		Near.PortWorld = FTransform(Swap == 0 ? Turn() : FQuat::Identity, FVector(5.0, 0.0, 0.0));
		const StarForge::Docking::FPortChoice Turned = StarForge::Docking::SelectNearestFreePort(FromOrigin, { Far, Near });
		TestTrue(*FString::Printf(TEXT("the near port chosen at its origin's 5 m, %s"),
				Swap == 0 ? TEXT("it turned and the far one square") : TEXT("it square and the far one turned")),
			Turned.ChosenIndex == 1 && FMath::IsNearlyEqual(Turned.ChosenDistance, 5.0, 1e-12));
	}

	// And not by whether CanDock would take a port: a square port 1 m off, which CanDock refuses (its -X and the
	// request's +X point opposite ways: forward pi, half a turn from nose-on), against one 2 m off turned half a turn
	// about Z, which CanDock takes (forward and up 0, inside the 3 m window). The near one is chosen.
	StarForge::Docking::FPortCandidate Facing;
	Facing.PortWorld = FTransform(FQuat(FVector::UpVector, UE_DOUBLE_PI), FVector(2.0, 0.0, 0.0));
	const StarForge::Docking::FPortChoice Acceptable = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(1.0, 0.0, 0.0)), Facing });
	TestTrue(TEXT("the near port chosen at 1 m, though CanDock would refuse it and take the far one"),
		Acceptable.ChosenIndex == 0 && FMath::IsNearlyEqual(Acceptable.ChosenDistance, 1.0, 1e-12));

	// And by the true distance off the axis, among the six of OffAxisField: the port at (6, 1, 1).
	const StarForge::Docking::FPortChoice OffAxis = StarForge::Docking::SelectNearestFreePort(FromOrigin, OffAxisField());
	TestTrue(TEXT("off the axis: of six, the one at (6, 1, 1), sqrt 38 m"),
		OffAxis.ChosenIndex == 2 && FMath::IsNearlyEqual(OffAxis.ChosenDistance, FMath::Sqrt(38.0), 1e-12));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDockingNearestFreePortSkipsTheOccupiedTest,
	"StarForge.Core.Docking.NearestFreePortSkipsTheOccupied",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)

bool FDockingNearestFreePortSkipsTheOccupiedTest::RunTest(const FString& Parameters)
{
	using namespace PortSelectionTests;
	// Occupancy is a state of the node (spec 9 of the second phase): a held port is not offered, however near.
	const StarForge::Docking::FPortChoice Choice = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(5.0, 0.0, 0.0), true), At(FVector(60.0, 0.0, 0.0)) });
	TestEqual(TEXT("the far free one"), Choice.ChosenIndex, 1);
	TestTrue(TEXT("a port is chosen, and the held one is not the runner-up"),
		Choice.Refusal == StarForge::Docking::EPortRefusal::None && Choice.RunnerUpIndex == INDEX_NONE);
	TestTrue(TEXT("at 60 m"), FMath::IsNearlyEqual(Choice.ChosenDistance, 60.0, 1e-12));
	// Still measured, so the log line can say why the near one was passed over.
	TestTrue(TEXT("the held one's distance is reported"),
		Choice.Distances.Num() == 2 && FMath::IsNearlyEqual(Choice.Distances[0], 5.0, 1e-12));

	// And after the free one: the held port second and nearer, so a filter that stopped at the first port taken
	// would take it.
	const StarForge::Docking::FPortChoice HeldAfter = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(60.0, 0.0, 0.0)), At(FVector(5.0, 0.0, 0.0), true) });
	TestTrue(TEXT("a held port after the free one, though nearer: not taken, not the runner-up"),
		HeldAfter.ChosenIndex == 0 && HeldAfter.RunnerUpIndex == INDEX_NONE);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDockingNearestFreePortRefusesWhenAllOccupiedTest,
	"StarForge.Core.Docking.NearestFreePortRefusesWhenAllOccupied",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)

bool FDockingNearestFreePortRefusesWhenAllOccupiedTest::RunTest(const FString& Parameters)
{
	using namespace PortSelectionTests;
	const StarForge::Docking::FPortChoice Choice = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(5.0, 0.0, 0.0), true), At(FVector(60.0, 0.0, 0.0), true) });
	TestTrue(TEXT("refused: all occupied"), Choice.Refusal == StarForge::Docking::EPortRefusal::AllOccupied);
	TestEqual(TEXT("no index"), Choice.ChosenIndex, static_cast<int32>(INDEX_NONE));
	TestTrue(TEXT("both distances reported for the line"), Choice.Distances.Num() == 2
		&& FMath::IsNearlyEqual(Choice.Distances[0], 5.0, 1e-12)
		&& FMath::IsNearlyEqual(Choice.Distances[1], 60.0, 1e-12));
	TestTrue(TEXT("and no runner-up, no tie"), Choice.RunnerUpIndex == INDEX_NONE && !Choice.bTie);

	// Held is held, whether or not it can be placed: every candidate held is "all occupied" even when one has an
	// origin and another a rotation that is not finite -- among candidates, only free ones are called unmeasurable.
	StarForge::Docking::FPortCandidate TwistedHeld;
	TwistedHeld.PortWorld = FTransform(FQuat(NaN, NaN, NaN, NaN), FVector(5.0, 0.0, 0.0));
	TwistedHeld.bOccupied = true;
	const StarForge::Docking::FPortChoice HeldBroken = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(NaN, 0.0, 0.0), true), TwistedHeld });
	TestTrue(TEXT("every port held, one origin and one rotation not finite: all occupied, the distances NaN and 5 m"),
		HeldBroken.Refusal == StarForge::Docking::EPortRefusal::AllOccupied && HeldBroken.ChosenIndex == INDEX_NONE
		&& HeldBroken.Distances.Num() == 2 && FMath::IsNaN(HeldBroken.Distances[0])
		&& FMath::IsNearlyEqual(HeldBroken.Distances[1], 5.0, 1e-12));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDockingNearestFreePortRefusesWithNoCandidatesTest,
	"StarForge.Core.Docking.NearestFreePortRefusesWithNoCandidates",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)

bool FDockingNearestFreePortRefusesWithNoCandidatesTest::RunTest(const FString& Parameters)
{
	using namespace PortSelectionTests;
	const StarForge::Docking::FPortChoice Choice =
		StarForge::Docking::SelectNearestFreePort(FromOrigin, TArray<StarForge::Docking::FPortCandidate>());
	TestTrue(TEXT("refused: no candidates"), Choice.Refusal == StarForge::Docking::EPortRefusal::NoCandidates);
	TestEqual(TEXT("no index"), Choice.ChosenIndex, static_cast<int32>(INDEX_NONE));
	TestEqual(TEXT("no distances"), Choice.Distances.Num(), 0);

	// First in the order of refusals: with nothing to choose from, that is the answer, even for a request that
	// cannot be placed -- whichever one component of its origin or of its rotation is not finite.
	for (const FBadOrigin& Bad : OneComponentBadOrigin())
	{
		const StarForge::Docking::FPortChoice Nowhere = StarForge::Docking::SelectNearestFreePort(
			FTransform(Bad.Origin), TArray<StarForge::Docking::FPortCandidate>());
		TestTrue(*FString::Printf(TEXT("no candidates, said before a request whose origin has %s: no index, no distances"),
				Bad.Name),
			Nowhere.Refusal == StarForge::Docking::EPortRefusal::NoCandidates && Nowhere.ChosenIndex == INDEX_NONE
			&& Nowhere.Distances.Num() == 0);
	}
	for (const FBadRotation& Bad : OneComponentBad())
	{
		const StarForge::Docking::FPortChoice TwistedNowhere = StarForge::Docking::SelectNearestFreePort(
			FTransform(Bad.Rotation, FVector::ZeroVector), TArray<StarForge::Docking::FPortCandidate>());
		TestTrue(*FString::Printf(TEXT("no candidates, said before a request whose rotation has %s alone: no index, no distances"),
				Bad.Name),
			TwistedNowhere.Refusal == StarForge::Docking::EPortRefusal::NoCandidates && TwistedNowhere.ChosenIndex == INDEX_NONE
			&& TwistedNowhere.Distances.Num() == 0);
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDockingNearestFreePortTieGoesToTheLowerIndexTest,
	"StarForge.Core.Docking.NearestFreePortTieGoesToTheLowerIndex",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)

bool FDockingNearestFreePortTieGoesToTheLowerIndexTest::RunTest(const FString& Parameters)
{
	using namespace PortSelectionTests;
	// Control N6's own numbers, in the game's centimetres (spec 7.5): the ship's port at (3000, 400,
	// -265), the pier core's ports at (0, -1810, -275) and (6000, -1810, -275). Whole numbers, so both
	// distances are sqrt(13 884 200) to the bit -- no tolerance for "almost equal", which there is
	// nothing to derive from.
	const StarForge::Docking::FPortChoice Choice = StarForge::Docking::SelectNearestFreePort(
		FTransform(FVector(3000.0, 400.0, -265.0)),
		{ At(FVector(0.0, -1810.0, -275.0)), At(FVector(6000.0, -1810.0, -275.0)) });
	TestEqual(TEXT("the lower index"), Choice.ChosenIndex, 0);
	TestTrue(TEXT("a port is chosen on a tie"), Choice.Refusal == StarForge::Docking::EPortRefusal::None);
	TestTrue(TEXT("a tie, said"), Choice.bTie);
	TestEqual(TEXT("the other is the runner-up"), Choice.RunnerUpIndex, 1);
	TestTrue(TEXT("and its distance equals the chosen one exactly"), Choice.RunnerUpDistance == Choice.ChosenDistance);
	TestTrue(TEXT("sqrt(13 884 200) cm, that is 37.26 m"), FMath::IsNearlyEqual(Choice.ChosenDistance, FMath::Sqrt(13884200.0), 1e-9));

	// And however the two are turned: a rotation does not break an exact tie. N6's ports, one square and one
	// given Turn(), swapped between two calls.
	for (int32 Swap = 0; Swap < 2; ++Swap)
	{
		StarForge::Docking::FPortCandidate Lower;
		Lower.PortWorld = FTransform(Swap == 0 ? Turn() : FQuat::Identity, FVector(0.0, -1810.0, -275.0));
		StarForge::Docking::FPortCandidate Higher;
		Higher.PortWorld = FTransform(Swap == 0 ? FQuat::Identity : Turn(), FVector(6000.0, -1810.0, -275.0));
		const StarForge::Docking::FPortChoice Turned = StarForge::Docking::SelectNearestFreePort(
			FTransform(FVector(3000.0, 400.0, -265.0)), { Lower, Higher });
		TestTrue(*FString::Printf(TEXT("N6 with %s: the lower index chosen, a tie said, the other the runner-up"),
				Swap == 0 ? TEXT("the lower port turned") : TEXT("the higher port turned")),
			Turned.Refusal == StarForge::Docking::EPortRefusal::None && Turned.ChosenIndex == 0 && Turned.bTie
			&& Turned.RunnerUpIndex == 1);
	}

	// And no tolerance: a port one representable step nearer, at the higher index, is the nearer one. An
	// "almost equal" in the choice would keep index 0; in the flag, it would call this a tie.
	const StarForge::Docking::FPortChoice Step = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(5.0, 0.0, 0.0)), At(FVector(std::nextafter(5.0, 0.0), 0.0, 0.0)) });
	TestEqual(TEXT("one step nearer is the nearer"), Step.ChosenIndex, 1);
	TestFalse(TEXT("and no tie is said"), Step.bTie);

	// A tie needs another port: one alone at the request's own origin, 0 m off, makes none, though with no
	// runner-up the runner-up's distance keeps its default 0.
	const StarForge::Docking::FPortChoice Alone = StarForge::Docking::SelectNearestFreePort(FromOrigin, { At(FVector::ZeroVector) });
	TestTrue(TEXT("a port alone is chosen, with no runner-up and no tie, even at 0 m"),
		Alone.Refusal == StarForge::Docking::EPortRefusal::None && Alone.ChosenIndex == 0 && Alone.RunnerUpIndex == INDEX_NONE
		&& !Alone.bTie);

	// And another port that could also be chosen: a held one and one whose rotation is not finite, both at
	// exactly the chosen distance, make no tie.
	StarForge::Docking::FPortCandidate TwistedAtFive;
	TwistedAtFive.PortWorld = FTransform(FQuat(NaN, NaN, NaN, NaN), FVector(5.0, 0.0, 0.0));
	const StarForge::Docking::FPortChoice Unequal = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(5.0, 0.0, 0.0)), At(FVector(5.0, 0.0, 0.0), true), TwistedAtFive });
	TestTrue(TEXT("the free one chosen; a held port and an unplaceable one at its distance: no runner-up, no tie"),
		Unequal.Refusal == StarForge::Docking::EPortRefusal::None && Unequal.ChosenIndex == 0
		&& Unequal.RunnerUpIndex == INDEX_NONE && !Unequal.bTie);

	// And an exact tie between ports that differ in each of the eight measures OffAxisField names: one at (3, 4, 0),
	// then one 5 m up, both exactly 5 m off. A tie taken by any of those measures is not said here, and a choice by
	// X, Y, XY or the sum takes the higher index.
	const StarForge::Docking::FPortChoice Corner = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(3.0, 4.0, 0.0)), At(FVector(0.0, 0.0, 5.0)) });
	TestTrue(TEXT("an exact tie, (3, 4, 0) against 5 m up: the lower index chosen, a tie said, the other the runner-up"),
		Corner.Refusal == StarForge::Docking::EPortRefusal::None && Corner.ChosenIndex == 0 && Corner.bTie
		&& Corner.RunnerUpIndex == 1);

	// And not broken by whether CanDock would take a port: two ports exactly 2 m off, the lower index square, which
	// CanDock refuses (forward pi), the higher turned half a turn about Z, which it takes (forward and up 0, inside
	// the 3 m window). The lower index is chosen.
	StarForge::Docking::FPortCandidate FacingTie;
	FacingTie.PortWorld = FTransform(FQuat(FVector::UpVector, UE_DOUBLE_PI), FVector(0.0, 2.0, 0.0));
	const StarForge::Docking::FPortChoice Docked = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(2.0, 0.0, 0.0)), FacingTie });
	TestTrue(TEXT("an exact tie at 2 m: the lower index chosen though CanDock would take only the higher, a tie said"),
		Docked.ChosenIndex == 0 && Docked.bTie && Docked.RunnerUpIndex == 1);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDockingNearestFreePortReportsTheRunnerUpTest,
	"StarForge.Core.Docking.NearestFreePortReportsTheRunnerUp",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)

bool FDockingNearestFreePortReportsTheRunnerUpTest::RunTest(const FString& Parameters)
{
	using namespace PortSelectionTests;
	// The second number for the log is the next FREE port that could also be chosen: the held one at 10 m
	// is not where the ship would go next, and naming it would send a pilot to a port he cannot take.
	const StarForge::Docking::FPortChoice Choice = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(5.0, 0.0, 0.0)), At(FVector(10.0, 0.0, 0.0), true), At(FVector(60.0, 0.0, 0.0)) });
	TestEqual(TEXT("chosen: the one at 5 m"), Choice.ChosenIndex, 0);
	TestEqual(TEXT("runner-up: the free one at 60 m"), Choice.RunnerUpIndex, 2);
	TestTrue(TEXT("at 60 m"), FMath::IsNearlyEqual(Choice.RunnerUpDistance, 60.0, 1e-12));
	TestFalse(TEXT("not a tie"), Choice.bTie);

	// By distance, not by order: of three other free ports the nearest is the runner-up, though it is neither
	// the first nor the last of them and comes before the chosen one.
	const StarForge::Docking::FPortChoice Order = StarForge::Docking::SelectNearestFreePort(FromOrigin,
		{ At(FVector(80.0, 0.0, 0.0)), At(FVector(60.0, 0.0, 0.0)), At(FVector(90.0, 0.0, 0.0)), At(FVector(5.0, 0.0, 0.0)) });
	TestTrue(TEXT("chosen the one at 5 m, last; runner-up the nearest of the other three, the one at 60 m"),
		Order.ChosenIndex == 3 && Order.RunnerUpIndex == 1);
	// And every free port's distance in the array, not only the chosen one's and the runner-up's.
	TestTrue(TEXT("every free port's distance in the array: 80, 60, 90 and 5 m"),
		Order.Distances.Num() == 4 && FMath::IsNearlyEqual(Order.Distances[0], 80.0, 1e-12)
		&& FMath::IsNearlyEqual(Order.Distances[1], 60.0, 1e-12) && FMath::IsNearlyEqual(Order.Distances[2], 90.0, 1e-12)
		&& FMath::IsNearlyEqual(Order.Distances[3], 5.0, 1e-12));

	// And by distance alone, however the other two are turned: the angles are not the runner-up's business
	// either. Ports at 60 m and one representable step further, one square and one given Turn(), swapped
	// between two calls, the further one first.
	for (int32 Swap = 0; Swap < 2; ++Swap)
	{
		StarForge::Docking::FPortCandidate Further;
		Further.PortWorld = FTransform(Swap == 0 ? FQuat::Identity : Turn(), FVector(std::nextafter(60.0, 61.0), 0.0, 0.0));
		StarForge::Docking::FPortCandidate Next;
		Next.PortWorld = FTransform(Swap == 0 ? Turn() : FQuat::Identity, FVector(60.0, 0.0, 0.0));
		const StarForge::Docking::FPortChoice Turned = StarForge::Docking::SelectNearestFreePort(
			FromOrigin, { Further, At(FVector(5.0, 0.0, 0.0)), Next });
		TestTrue(*FString::Printf(TEXT("runner-up: the one at 60 m, %s"),
				Swap == 0 ? TEXT("it turned and the further one square") : TEXT("it square and the further one turned")),
			Turned.ChosenIndex == 1 && Turned.RunnerUpIndex == 2 && FMath::IsNearlyEqual(Turned.RunnerUpDistance, 60.0, 1e-12));
	}

	// And by the true distance off the axis, among the six of OffAxisField: the port at (6.5, 1, 1).
	const StarForge::Docking::FPortChoice OffAxis = StarForge::Docking::SelectNearestFreePort(FromOrigin, OffAxisField());
	TestTrue(TEXT("runner-up off the axis: of the five others, the one at (6.5, 1, 1), sqrt 44.25 m"),
		OffAxis.ChosenIndex == 2 && OffAxis.RunnerUpIndex == 4
		&& FMath::IsNearlyEqual(OffAxis.RunnerUpDistance, FMath::Sqrt(44.25), 1e-12));

	// And whatever stands after it: a held port and one whose rotation is not finite, both at 10 m and so nearer than
	// the runner-up at 60 m, come after it in the array, so a filter that stopped at the first runner-up taken would
	// take one of them.
	StarForge::Docking::FPortCandidate TwistedAtTen;
	TwistedAtTen.PortWorld = FTransform(FQuat(NaN, NaN, NaN, NaN), FVector(10.0, 0.0, 0.0));
	const StarForge::Docking::FPortChoice After = StarForge::Docking::SelectNearestFreePort(FromOrigin,
		{ At(FVector(5.0, 0.0, 0.0)), At(FVector(60.0, 0.0, 0.0)), At(FVector(10.0, 0.0, 0.0), true), TwistedAtTen });
	TestTrue(TEXT("runner-up: the free one at 60 m, though a held port and an unplaceable one at 10 m come after it"),
		After.ChosenIndex == 0 && After.RunnerUpIndex == 1 && !After.bTie);

	// And not by whether CanDock would take it: of the two others, the square port at 2 m, which CanDock refuses, is
	// the runner-up, not the one 2.5 m off turned half a turn about Z, which it takes.
	StarForge::Docking::FPortCandidate FacingNext;
	FacingNext.PortWorld = FTransform(FQuat(FVector::UpVector, UE_DOUBLE_PI), FVector(0.0, 2.5, 0.0));
	const StarForge::Docking::FPortChoice Second = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(1.0, 0.0, 0.0)), At(FVector(2.0, 0.0, 0.0)), FacingNext });
	TestTrue(TEXT("runner-up: the square port at 2 m, though CanDock would take only the one at 2.5 m"),
		Second.ChosenIndex == 0 && Second.RunnerUpIndex == 1);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDockingNearestFreePortNeverChoosesTheUnmeasurableTest,
	"StarForge.Core.Docking.NearestFreePortNeverChoosesTheUnmeasurable",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)

bool FDockingNearestFreePortNeverChoosesTheUnmeasurableTest::RunTest(const FString& Parameters)
{
	using namespace PortSelectionTests;
	// The unmeasurable one first, where "the first one seen" would take it.
	const StarForge::Docking::FPortChoice Finite = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(NaN, 0.0, 0.0)), At(FVector(60.0, 0.0, 0.0)) });
	TestEqual(TEXT("a port nobody can place is passed over"), Finite.ChosenIndex, 1);
	TestEqual(TEXT("and not named the runner-up"), Finite.RunnerUpIndex, static_cast<int32>(INDEX_NONE));
	TestTrue(TEXT("its distance NaN, not a calm number"), Finite.Distances.Num() == 2 && FMath::IsNaN(Finite.Distances[0]));

	// An origin not finite in any one component, NaN or infinite, is passed over and is not the runner-up, and its
	// distance is NaN, not infinity: one value for a distance not measured, as the header says.
	for (const FBadOrigin& Bad : OneComponentBadOrigin())
	{
		const StarForge::Docking::FPortChoice Far = StarForge::Docking::SelectNearestFreePort(
			FromOrigin, { At(Bad.Origin), At(FVector(60.0, 0.0, 0.0)) });
		TestTrue(*FString::Printf(TEXT("an origin with %s: passed over, the other chosen, not the runner-up, its distance NaN"),
				Bad.Name),
			Far.Refusal == StarForge::Docking::EPortRefusal::None && Far.ChosenIndex == 1 && Far.RunnerUpIndex == INDEX_NONE
			&& Far.Distances.Num() == 2 && FMath::IsNaN(Far.Distances[0]));
	}

	const StarForge::Docking::FPortChoice None = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(NaN, 0.0, 0.0)), At(FVector(0.0, NaN, 0.0)) });
	TestTrue(TEXT("every free one unmeasurable: refused as unmeasurable"),
		None.Refusal == StarForge::Docking::EPortRefusal::Unmeasurable && None.ChosenIndex == INDEX_NONE);
	TestTrue(TEXT("and both distances NaN, neither origin being finite"),
		None.Distances.Num() == 2 && FMath::IsNaN(None.Distances[0]) && FMath::IsNaN(None.Distances[1]));

	const StarForge::Docking::FPortChoice HeldAndBroken = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(NaN, 0.0, 0.0)), At(FVector(5.0, 0.0, 0.0), true) });
	TestTrue(TEXT("the only free one unmeasurable, the other held: unmeasurable"),
		HeldAndBroken.Refusal == StarForge::Docking::EPortRefusal::Unmeasurable);
	TestTrue(TEXT("and the held one's distance is reported all the same"),
		HeldAndBroken.Distances.Num() == 2 && FMath::IsNearlyEqual(HeldAndBroken.Distances[1], 5.0, 1e-12));

	// A held port's distance keeps the same rule: an origin not finite gives NaN, held or not.
	const StarForge::Docking::FPortChoice HeldFar = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(std::numeric_limits<double>::infinity(), 0.0, 0.0), true), At(FVector(60.0, 0.0, 0.0)) });
	TestTrue(TEXT("a held port with an infinite origin: its distance NaN"),
		HeldFar.ChosenIndex == 1 && HeldFar.Distances.Num() == 2 && FMath::IsNaN(HeldFar.Distances[0]));

	// A sound origin and a rotation nobody can read: CanDock refuses its NaN angles for ever (the
	// review's N35), so a choice by distance alone would send the ship to it while a healthy port
	// stood further off. Nearer, and first, so both "the nearest" and "the first seen" would take it.
	StarForge::Docking::FPortCandidate Twisted;
	Twisted.PortWorld = FTransform(FQuat(NaN, NaN, NaN, NaN), FVector(5.0, 0.0, 0.0));
	const StarForge::Docking::FPortChoice Rotated = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { Twisted, At(FVector(60.0, 0.0, 0.0)) });
	TestEqual(TEXT("a port whose rotation is not finite is passed over"), Rotated.ChosenIndex, 1);
	TestEqual(TEXT("and not named the runner-up either"), Rotated.RunnerUpIndex, static_cast<int32>(INDEX_NONE));
	TestTrue(TEXT("its distance measured all the same: its origin is sound"),
		Rotated.Distances.Num() == 2 && FMath::IsNearlyEqual(Rotated.Distances[0], 5.0, 1e-12));

	// And after a healthy one: the same port second and nearer, so a filter that stopped at the first port taken
	// would take it.
	const StarForge::Docking::FPortChoice RotatedAfter = StarForge::Docking::SelectNearestFreePort(
		FromOrigin, { At(FVector(60.0, 0.0, 0.0)), Twisted });
	TestTrue(TEXT("a port whose rotation is not finite, after the chosen one and nearer: not taken, not the runner-up"),
		RotatedAfter.ChosenIndex == 0 && RotatedAfter.RunnerUpIndex == INDEX_NONE);

	// And every free one unmeasurable by its rotation alone, both at sound origins.
	StarForge::Docking::FPortCandidate TwistedFar;
	TwistedFar.PortWorld = FTransform(FQuat(NaN, NaN, NaN, NaN), FVector(60.0, 0.0, 0.0));
	const StarForge::Docking::FPortChoice Unturnable = StarForge::Docking::SelectNearestFreePort(FromOrigin, { Twisted, TwistedFar });
	TestTrue(TEXT("every free one unmeasurable by its rotation: refused as unmeasurable"),
		Unturnable.Refusal == StarForge::Docking::EPortRefusal::Unmeasurable && Unturnable.ChosenIndex == INDEX_NONE);
	TestTrue(TEXT("and their distances reported all the same, their origins being sound: 5 m and 60 m"),
		Unturnable.Distances.Num() == 2 && FMath::IsNearlyEqual(Unturnable.Distances[0], 5.0, 1e-12)
		&& FMath::IsNearlyEqual(Unturnable.Distances[1], 60.0, 1e-12));

	// Any one component not finite is enough.
	for (const FBadRotation& Bad : OneComponentBad())
	{
		StarForge::Docking::FPortCandidate Partly;
		Partly.PortWorld = FTransform(Bad.Rotation, FVector(5.0, 0.0, 0.0));
		const StarForge::Docking::FPortChoice PartChoice =
			StarForge::Docking::SelectNearestFreePort(FromOrigin, { Partly, At(FVector(60.0, 0.0, 0.0)) });
		TestTrue(*FString::Printf(TEXT("a rotation with %s alone: passed over, and not the runner-up"), Bad.Name),
			PartChoice.ChosenIndex == 1 && PartChoice.RunnerUpIndex == INDEX_NONE);
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDockingNearestFreePortRefusesAnUnmeasurableRequestTest,
	"StarForge.Core.Docking.NearestFreePortRefusesAnUnmeasurableRequest",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)

bool FDockingNearestFreePortRefusesAnUnmeasurableRequestTest::RunTest(const FString& Parameters)
{
	using namespace PortSelectionTests;
	const StarForge::Docking::FPortChoice Free = StarForge::Docking::SelectNearestFreePort(
		FTransform(FVector(NaN, 0.0, 0.0)), { At(FVector(5.0, 0.0, 0.0)), At(FVector(60.0, 0.0, 0.0)) });
	TestTrue(TEXT("a request from nowhere is unmeasurable"), Free.Refusal == StarForge::Docking::EPortRefusal::Unmeasurable);

	// And it says so before it says anything about occupancy: a ship that cannot be placed is not told
	// the ports are full, which would send whoever reads it to look at the wrong thing.
	const StarForge::Docking::FPortChoice Held = StarForge::Docking::SelectNearestFreePort(
		FTransform(FVector(NaN, 0.0, 0.0)), { At(FVector(5.0, 0.0, 0.0), true), At(FVector(60.0, 0.0, 0.0), true) });
	TestTrue(TEXT("unmeasurable, not all occupied"), Held.Refusal == StarForge::Docking::EPortRefusal::Unmeasurable);

	const StarForge::Docking::FPortChoice Infinite = StarForge::Docking::SelectNearestFreePort(
		FTransform(FVector(std::numeric_limits<double>::infinity(), 0.0, 0.0)), { At(FVector(5.0, 0.0, 0.0)) });
	TestTrue(TEXT("an infinite request is unmeasurable too"), Infinite.Refusal == StarForge::Docking::EPortRefusal::Unmeasurable);

	const StarForge::Docking::FPortChoice Twisted = StarForge::Docking::SelectNearestFreePort(
		FTransform(FQuat(NaN, NaN, NaN, NaN), FVector::ZeroVector), { At(FVector(5.0, 0.0, 0.0)) });
	TestTrue(TEXT("a request whose rotation is not finite is unmeasurable"),
		Twisted.Refusal == StarForge::Docking::EPortRefusal::Unmeasurable);
	// Its origin is sound, so a distance could be measured from it; refused first, none is.
	TestTrue(TEXT("and nothing is measured: the distance stays NaN"),
		Twisted.Distances.Num() == 1 && FMath::IsNaN(Twisted.Distances[0]));
	TestEqual(TEXT("and nothing is chosen"), Twisted.ChosenIndex, static_cast<int32>(INDEX_NONE));

	// An origin not finite in any one component, NaN or infinite: refused before anything is measured, so no port
	// is chosen, none is the runner-up, and every distance is NaN -- with the ports free, and with every one held,
	// where the answer is not "all occupied".
	for (const FBadOrigin& Bad : OneComponentBadOrigin())
	{
		for (const bool bHeld : { false, true })
		{
			const StarForge::Docking::FPortChoice Nowhere = StarForge::Docking::SelectNearestFreePort(
				FTransform(Bad.Origin), { At(FVector(5.0, 0.0, 0.0), bHeld), At(FVector(60.0, 0.0, 0.0), bHeld) });
			TestTrue(*FString::Printf(TEXT("a request with its origin %s, %s: unmeasurable, nothing chosen, every distance NaN"),
					Bad.Name, bHeld ? TEXT("every port held") : TEXT("the ports free")),
				Nowhere.Refusal == StarForge::Docking::EPortRefusal::Unmeasurable && Nowhere.ChosenIndex == INDEX_NONE
				&& Nowhere.RunnerUpIndex == INDEX_NONE && !Nowhere.bTie && Nowhere.Distances.Num() == 2
				&& FMath::IsNaN(Nowhere.Distances[0]) && FMath::IsNaN(Nowhere.Distances[1]));
		}
	}

	// A request whose rotation is not finite, with every port held: unmeasurable still, not "all occupied", and
	// every distance NaN.
	const StarForge::Docking::FPortChoice TwistedAndFull = StarForge::Docking::SelectNearestFreePort(
		FTransform(FQuat(NaN, NaN, NaN, NaN), FVector::ZeroVector),
		{ At(FVector(5.0, 0.0, 0.0), true), At(FVector(60.0, 0.0, 0.0), true) });
	TestTrue(TEXT("a twisted request with every port held: unmeasurable, nothing chosen, every distance NaN"),
		TwistedAndFull.Refusal == StarForge::Docking::EPortRefusal::Unmeasurable && TwistedAndFull.ChosenIndex == INDEX_NONE
		&& TwistedAndFull.Distances.Num() == 2
		&& FMath::IsNaN(TwistedAndFull.Distances[0]) && FMath::IsNaN(TwistedAndFull.Distances[1]));

	// One component is enough for the request's rotation too, each in turn, with the port free and with it held.
	for (const FBadRotation& Bad : OneComponentBad())
	{
		for (const bool bHeld : { false, true })
		{
			const StarForge::Docking::FPortChoice Partly = StarForge::Docking::SelectNearestFreePort(
				FTransform(Bad.Rotation, FVector::ZeroVector), { At(FVector(5.0, 0.0, 0.0), bHeld) });
			TestTrue(*FString::Printf(TEXT("a request whose rotation has %s alone, %s: unmeasurable, nothing chosen, its distance NaN"),
					Bad.Name, bHeld ? TEXT("the port held") : TEXT("the port free")),
				Partly.Refusal == StarForge::Docking::EPortRefusal::Unmeasurable && Partly.ChosenIndex == INDEX_NONE
				&& Partly.Distances.Num() == 1 && FMath::IsNaN(Partly.Distances[0]));
		}
	}
	return true;
}
