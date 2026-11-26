# Three Long Nights

An ASCII grid-based survival game written in C++ with no external libraries or engine, run entirely in your terminal. Survive 300 ticks to be rescued, but be careful not to succumb to the wilderness.

![Gameplay](assets/ThreeLongNights.gif)

## About

While on a helicopter ride over a patch of the American wilderness, your helicopter crashes, leaving you in a patch of forest surrounded by an impenetrable treeline. Rescue is three days away. You must pick berries, look for fresh water, hunt animals, and avoid bears and wolves to make it out alive.

## How to Play

Three Long Nights uses a five-button control system with W/A/S/D for traditional movement and X to open up the interact menu (all buttons must be typed with ENTER after to submit it as your move). You must manage your hunger and thirst by eating berries and drinking from water tiles while avoiding the bear and the same pack of wolves that migrate around the area during night. If you survive 300 ticks, rescue arrives.

## Running It
Requires Windows 10 or later.

Download the .exe from the Releases page; keep in mind Windows SmartScreen will send a warning as it's unsigned. To play, press "More info" and "Run Anyway".

Alternatively, you may clone and open ThreeLongNights.slnx in Visual Studio 2022+ using build Release x64.

This project will only run on Windows as it uses ANSI escape sequences to render the world.

## Technical Overview

**The World:** a flat `std::vector<Tile>` with a single `cellIndex(x, y)` translation between the coordinates given and the storage in the vector. There are three terrain types. Tiles calculate resource availability on access rather than being refreshed by a frame-by-frame sweep.

**Entities:** abstract `Animal` base with `takeTurn` as the polymorphic entry point. There are four species, all child classes of `Animal`, which are held as `std::vector<Animal*>` over stack objects. Movement, occupancy, and terrain rules live in the base and are shared by every species.

**AI:** the bear defends its territory (assigned and fixed) by day and forages for water and berries at night, competing with the player for the same resources. The wolf pack is three persistent objects that spawn at a random map edge at nightfall and traverse to the opposite side. Aggression is shared and HP persists, so a wolf that is killed by the player remains dead for all remaining ticks. Boars roam, avoid the bear, and charge when attacked. Chickens always flee.

**Movement:** a greedy algorithm. Each animal steps to the neighboring tile that reduces the Manhattan distance to its target. Because every step can only alter the distance by +/- 1, an animal aligned with its target but blocked by water has no improving move. Legal candidates are collected during the movement analyzing pass, and when there is no tile that is a direct improvement, one is chosen at random.

**Rendering:** player-centered viewport with a radius of 3 during the day and a radius of 2 during the night. ANSI escape sequences provide color and screen clearing. Tiles record whether they have been discovered by the player or not, which feeds the game end exploration stat.

**Player systems:** health, hunger and thirst on independent randomised drain intervals. Every action costs a tick, even if the player doesn't move. Three ways to die, with the cause derived at the death screen (if the player does not survive all 300 ticks).

## Design Notes

**Resource availability is computed at access, not swept every frame.** Each tile containing a resource decides whether it has the resource based on the last tick it was harvested on. The cost is that a query mutates the tile; the benefit is that no per-tick pass over the world exists, and players and animals hit the identical rule.

**Greedy movement was decided on over pathfinding.** Animals see one tile ahead and round simple obstacles, but can be trapped by concave ones. That ceiling is deliberate. The alternative is a real pathfinder, which I have decided is more machinery and complexity than the size of the grid justifies.

**Events return text instead of printing it.** Because the screen is cleared every frame, anything printed during turn resolution would be wiped before the player could read it. Turn events append to a message log instead, which the renderer prints below the map and then clears, separating when something happens from when it is shown.
