/* FILE 2 ONLY | engine > starting up > zombie_step_pairs_f2.c */
/* File 2 keeps these pairs in MAIN. The zombie's sub-step byte picks
   the first or second function in GAME, usually setup followed by a loop. */
#include "zombie_substeps_f2.h"

/* Rush, pause and reach. */
ZombieStep D_00249D60[2] = { Zombie_RushStart, (ZombieStep)func_00676100 };
ZombieStep D_00249D68[2] = { Zombie_PauseStart, (ZombieStep)Zombie_PauseTick };
ZombieStep D_00249D70[2] = { Zombie_ReachForTargetStart, Zombie_ReachForTargetLoop };

/* Movement by point, route or placement. */
ZombieStep D_00249D78[2] = { Zombie_GoToPointStart, (ZombieStep)Zombie_GoToPointWalk };
ZombieStep D_00249D80[2] = { Zombie_GoAroundObstacleStart, (ZombieStep)Zombie_WalkToBarrierOrPoint };
ZombieStep D_00249D88[2] = { Zombie_ReturnHomeStart, (ZombieStep)func_00677C70 };
ZombieStep D_00249D90[2] = { Zombie_FollowRouteStart, Zombie_FollowRouteLoop };
ZombieStep D_00249D98[2] = { Zombie_StandAtPlacementStart, Zombie_StandAtPlacementWait };

/* Chase, lie after a grab, wait for a target, walk after it or lie still. */
ZombieStep D_00249DA0[2] = { Zombie_ReachChaseStart, Zombie_ReachChaseLoop };
ZombieStep D_00249DA8[2] = { func_006783F0, (ZombieStep)Zombie_PauseTickEndAtZero };
ZombieStep D_00249DB0[2] = { Zombie_LieInWaitStart, Zombie_LieInWaitForTarget };
ZombieStep D_00249DB8[2] = { Zombie_WalkAfterTargetStart, (ZombieStep)func_00678A10 };
ZombieStep D_00249DC0[2] = { func_00679180, Zombie_LieForAWhileCountdown };

/* Grab and swipe. */
ZombieStep D_00249DC8[2] = { Zombie_ReachGrabStart, (ZombieStep)Zombie_ReachGrabTry };
ZombieStep D_00249DD0[2] = { Zombie_SwipeStart, func_0067C150 };

/* Delay at a door and walk out of it. */
ZombieStep D_00249DE0[2] = { Zombie_DoorDelayStart, Zombie_HideWhenTimerEnds };
ZombieStep D_00249DE8[2] = { (ZombieStep)Zombie_AppearAtDoorStart, Zombie_AppearAtDoorWait };
