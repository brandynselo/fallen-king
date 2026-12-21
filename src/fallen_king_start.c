#include "global.h"
#include "event_data.h"
#include "fallen_king_start.h"
#include "overworld.h"
#include "constants/flags.h"
#include "constants/heal_locations.h"
#include "constants/maps.h"

// Where the player stands when a sandbox game starts: in front of the plaza fountain.
#define OLD_ILLUMIS_START_X 29
#define OLD_ILLUMIS_START_Y 31

// Picked at the end of the intro speech and only read while the new game is set up,
// so it never needs to be saved.
static EWRAM_DATA bool8 sStartInOldIllumis = FALSE;

void FallenKingStart_SetOldIllumis(bool8 startInOldIllumis)
{
    sStartInOldIllumis = startInOldIllumis;
}

bool8 FallenKingStart_IsOldIllumis(void)
{
    return sStartInOldIllumis;
}

// Sandbox start: skips the truck and Littleroot. The player gets the running shoes right away
// and the inn becomes the whiteout point, since the player's house was never visited.
void FallenKingStart_WarpToOldIllumis(void)
{
    FlagSet(FLAG_SYS_B_DASH);
    SetLastHealLocationWarp(HEAL_LOCATION_OLD_ILLUMIS);
    SetWarpDestination(MAP_GROUP(MAP_OLD_ILLUMIS), MAP_NUM(MAP_OLD_ILLUMIS), WARP_ID_NONE, OLD_ILLUMIS_START_X, OLD_ILLUMIS_START_Y);
    WarpIntoMap();
}
