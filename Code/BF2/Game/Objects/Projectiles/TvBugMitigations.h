// [CHOSEN, not recovered] Local server-side mitigations for two retail TV-missile defects; no upstream
// issue, not for upstream. Both settings default to on (tv-wreck-hold 1, tv-bug-hints 1); 0 keeps
// retail behaviour. Documented in docs/server-extension.md "Local gameplay settings".
//
// tv-wreck-hold (float seconds): a client removes a missile's camera from the gunner seat through the
// missile's launcher weak pointer, which is cleared when the launcher's vehicle goes into the object
// cache. A vehicle destroyed and cached while its missile still flies keeps that camera in its seat;
// after the respawn the next missile of that seat is ignored in favour of the stale camera (the
// gunner sees another missile, or the cached missile's parking spot). Above 0, the server keeps such a
// wreck out of the cache until every camera missile it launched has ended, plus this many seconds so
// the clients see the missile end first. A hold never lasts more than kTvWreckHoldCap seconds.
//
// tv-bug-hints (int): non-zero sends every player a chat line, "<bug> bug detected (<player>)", when
// the server sees one of the two defects happen to a player: a vehicle weapon put away between the two
// steps that start its reload (the reload waits until the weapon is selected again), or a new missile
// camera ignored for a stale one.
// Functions live in GenericProjectile.cpp.

#ifndef GAME_OBJECTS_PROJECTILES_TVBUGMITIGATIONS_H
#define GAME_OBJECTS_PROJECTILES_TVBUGMITIGATIONS_H

namespace dice {
namespace hfe {
namespace world {

class GenericProjectile;
class IObject;
class IPlayer;

namespace tvBugMitigations {

/// Longest a wreck is held for one missile, seconds from its launch.
const double kTvWreckHoldCap = 30.0;

/// Records that projectile's camera was added to the seat of launcherWeapon's vehicle (server, when
/// tv-wreck-hold is on). A projectile already recorded is ended first.
void noteCameraEnabled(const GenericProjectile* projectile, IObject* launcherWeapon);

/// Records that projectile's camera was removed, or could not be removed, at the end of its flight.
void noteCameraDisabled(const GenericProjectile* projectile);

/// @return True when tv-wreck-hold is on and vehicle (a root object) launched a camera missile that is
///         still flying or ended less than tv-wreck-hold seconds ago. Server only; logs each new hold.
bool holdWreck(IObject* vehicle);

/// Sends every player "<bug> bug detected (<player name>)" when tv-bug-hints is on, at most once per 15
/// seconds for each player and kind (0 reload, 1 camera). Server only; no-op for a null player.
void hint(IPlayer* player, int kind, const char* bug);

} // namespace tvBugMitigations
} // namespace world
} // namespace hfe
} // namespace dice

#endif // GAME_OBJECTS_PROJECTILES_TVBUGMITIGATIONS_H
