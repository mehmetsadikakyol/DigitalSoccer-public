# Digital Soccer

A 3D free-kick football game for Android and iOS, built on my own C++ engine
([msAEngine](https://github.com/mehmetsadikakyol/msAEngine-public)).

## Repository layout

| Folder | Contents |
|---|---|
| `game/` | Game code shared by both platforms (C++): ball flight and shot calculation, goalkeeper and defender AI, game modes, menus, replays, localization |
| `android/` | Android app (Java + JNI bridge, ndk-build), Play Games v2, Play Billing, AdMob/UMP |
| `ios/` | iOS app (Objective-C + C++ bridge), Game Center, StoreKit, Google Mobile Ads via SPM |
| `assets/` | Models, textures, levels, sounds and fonts |

Each folder keeps its own git history; they were developed as separate repositories and merged here.

## Highlights

- Cross-platform online multiplayer: a WebSocket client on both platforms talks to a Cloudflare Workers / Durable Objects relay, so Android and iOS players are matched together, with a CPU opponent fallback when no one is found
- PBR shading for players, ball and stadium (see msAEngine)
- Localized into multiple languages, including Simplified and Traditional Chinese with a subset font atlas
- Game modes: tournament, survival, hit targets, wall kick, random shots

## Notes

Third-party SDKs (FreeType, libzip, ad SDK binaries) and signing/license keys are not included.
The original Android/iOS code dates back to 2016; the history here covers its modernization since 2025.
