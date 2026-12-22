# TIME SHIFT Android content budget (hard cap: 5.0 GB)

This is the maximum installed game-content budget, not the development toolchain budget. Unreal Engine editor, source checkout, shader caches and Android SDK/NDK are not counted in the installed game's size.

| Content group | Budget |
|---|---:|
| Base executable, engine runtime and native libraries | 450 MB |
| Shared hero, enemy, horse, weapons, rigs and animation sets | 850 MB |
| Medieval world (first full region) | 900 MB |
| Ancient world | 550 MB |
| Modern world | 500 MB |
| Future world | 550 MB |
| Textures, materials and shared environment assets | 450 MB |
| Audio, voice and music | 250 MB |
| UI, localization, cinematics and VFX | 250 MB |
| Patch/streaming headroom | 250 MB |
| **Total ceiling** | **5,000 MB** |

## Rules to keep the package below the cap

- Use ASTC texture compression on supported devices, with ETC2 fallback only where required.
- Author texture sizes by screen coverage: hero and close-up assets can use higher resolution; background props and distant surfaces use smaller textures.
- Enable texture streaming and mipmaps. Do not ship uncompressed source textures.
- Use skeletal mesh LODs, static mesh LODs, HLODs and distance culling. Use modular environment kits across eras rather than four copies of common props.
- Reuse shared skeletons, animation clips, materials and VFX. Avoid duplicate assets under different names.
- Compress audio, localize dialogue selectively and avoid shipping unused language packs.
- Split optional cinematic and high-resolution packs into optional downloads. The core playable experience must remain complete without them.
- Do not include editor-only assets, source art, debug content or unused plugins in Shipping builds.
- Measure the cooked Android package after every release candidate. The size budget is a hard test, not a guess.

## Quality/performance tiers

- Baseline Android tier: 30 FPS target, reduced shadows, lower texture pool and shorter view distance.
- High Android tier: 45–60 FPS target on devices that sustain it, higher texture pool and longer view distance.
- Desktop-quality concept visuals are not a promise of equal fidelity on every Android phone. The game must be profiled on actual target devices.
