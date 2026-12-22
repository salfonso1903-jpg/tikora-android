# TIME SHIFT — Unreal Engine 5 project foundation

This folder is a native Unreal Engine C++ project foundation. It replaces the previous HTML/Three.js demo as the intended long-term production base.

## Current source included
- Third-person character movement, spring-arm follow camera and jump.
- Melee trace with damage application and an animation-montage hook.
- Four-era manager (Ancient, Medieval, Modern, Future) that swaps groups of placed world actors.
- Enemy/weapon/interaction extension points intended for Blueprint authoring.
- Android input mappings, virtual joystick defaults, Vulkan + OpenGL ES compatibility options and a mobile rendering baseline.

## Important: what is not included yet
This is **not a finished game and does not contain the promised cinematic world assets**. It does not yet include a cooked map, animation blueprints, character/horse/weapon assets, mission scripting, AI, networking, or a tested Android package. The source is the foundation those production assets and systems must be built on. No APK is produced by this repository workflow.

## Open on a development PC
1. Install a matching Unreal Engine 5 release from the Epic Games Launcher and the Android platform support components.
2. Open `TIME_SHIFT.uproject`. Let Unreal generate project files and compile the C++ module.
3. Create `Content/Maps/L_Main` and assign it as the default startup map.
4. Add a third-person skeletal character mesh and an Animation Blueprint to the character mesh component. Assign an attack montage to `AttackMontage`.
5. Place one `TimeShiftEraManager` in the level. Assign the four sets of environment actors to the matching era arrays.
6. Add NavMeshBoundsVolume and authored enemy Blueprints; configure collision channels so melee traces hit enemy pawns.
7. Build and profile on the actual target Android phone. Enable Vulkan and keep OpenGL ES 3.2 fallback for compatible devices.

## First production milestone
Do not attempt four huge worlds or MMO networking simultaneously. Finish one polished vertical slice first: a detailed medieval fortress district, one hero with complete locomotion/combat animations, mounted horse, one enemy archetype, one quest, one time portal and stable mobile performance. Then reuse the gameplay systems for Ancient, Modern and Future eras. Multiplayer comes after server-authoritative combat and persistence are designed.

## Mobile graphics
UE mobile quality is hardware-dependent. Use device scalability tiers and test on actual phones. Do not assume desktop Nanite/Lumen settings or the experimental desktop renderer on Android are safe defaults. See Epic's mobile and Vulkan documentation linked below.
