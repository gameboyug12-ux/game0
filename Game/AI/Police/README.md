# Game Police AI (C++20)
Standalone gameplay AI module; it is not part of XWe Core.

- `PoliceAI`: officer finite-state controller (patrol/respond/investigate/pursuit/search/arrest/transport).
- `IPoliceWorld`: engine/game adapter interface. Implement these callbacks using your entity, navigation, perception and arrest systems.
- `PoliceDispatch`: incident queue and unit assignment bookkeeping.
- Add this directory to the game's CMake build and implement an `IPoliceWorld` adapter.

The module deliberately does not depend on renderer, engine-core, or platform APIs.
