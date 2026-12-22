# TIME SHIFT — Unreal Engine 5 source foundation

This is a native Unreal Engine C++ project foundation for the planned four-era, third-person action-adventure game. It is not the old HTML/Three.js phone demo.

## Gameplay code currently present
- Third-person character movement, spring-arm follow camera, jump, mouse/gamepad axis mappings and mobile virtual joystick baseline.
- Melee line trace, attack cooldown, animation-montage hook and point-damage dispatch.
- Player health component with health/death events and replicated health properties.
- Enemy character foundation with AIController pursuit, attack distance, attack cooldown, attack montage hook and a health component.
- Four-era manager that activates one authored set of world actors at a time: Ancient, Medieval, Modern and Future.
- Portal actor with functions to switch to a particular era or cycle to the next era.
- Horse character foundation with server-authority mount/dismount functions and a saddle socket setting.
- Data-asset quest definitions and a quest component with progress/completion/reward-claim events.
- SaveGame data model and GameInstance save subsystem for level, XP, gold, health, era and player transform.
- Android package settings, touch control baseline and mobile-oriented rendering settings.

## Not yet built — do not treat this as a finished game
The repo does not yet include a playable, authored level or the high-fidelity assets shown in the concept images. It still needs:
- Finished hero, enemy, horse, vehicle and weapon skeletal meshes with production materials and textures.
- Locomotion, horse-riding, hit-reaction, melee, ranged-combat, death and cinematic animation blueprints/montages.
- Detailed environments for all four eras, lighting, set dressing, destruction and portal VFX.
- A complete HUD, inventory, equipment, character progression, shops and mission presentation.
- Authored quest content, spawn points, navigation mesh, enemy behaviour tuning and boss encounters.
- Multiplayer session backend, server-authoritative combat, replicated world state, persistence service, matchmaking and anti-cheat.
- Unreal Editor compilation, packaged Android build and physical-device performance, memory, thermal and gameplay testing.

The C++ has not been compiled in Unreal Editor in this environment. This repo branch does not contain an Unreal-generated map asset or cooked content, and no Unreal Android APK has been produced. A build toolchain with a licensed Unreal Engine installation and Android SDK/NDK is required to make and test that APK.

## Recommended production order
1. Build one polished medieval fortress vertical slice: one hero, one enemy type, one quest, a horse, a time portal, combat animations, save/load and mobile HUD.
2. Profile that slice on the actual Android target device; fix frame rate, load times, memory and thermal behaviour.
3. Reuse the stable systems to author the Ancient, Modern and Future eras.
4. Add online sessions and server-authoritative gameplay only after offline combat, progression and persistence are reliable.
5. Expand to larger battlefields, factions, sieges, mounts, vehicles and live events.

## Open on a development PC
1. Install a matching Unreal Engine 5 version in Epic Games Launcher and add Android SDK/NDK platform support.
2. Open TIME_SHIFT.uproject, generate project files and compile the C++ module.
3. Create Content/Maps/L_Main, make it the default map, and author the first fortress arena.
4. Create a Blueprint derived from ATimeShiftCharacter; assign a high-quality rigged hero mesh, locomotion Animation Blueprint and attack montage.
5. Create enemy Blueprints derived from ATimeShiftEnemyCharacter; assign rigged meshes and animations. Add a NavMeshBoundsVolume and tune AI navigation.
6. Place a ATimeShiftEraManager; assign the four era actor collections, then place portals and configure their destinations.
7. Create quest Data Assets and bind quest, health, inventory, interaction and save events to the HUD.
8. Configure a horse skeletal mesh with a Saddle socket and mount/dismount animations.
9. Package and profile on actual Android hardware. Keep quality tiers for different device classes.

No quality or feature should be marked complete until it is built, tested and verified in the packaged Android game.
