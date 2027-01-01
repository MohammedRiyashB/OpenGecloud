# Architecture

## Design goal

OpenGecloud is a TV-first client, not a browser launcher. The WGT shell owns TV navigation and diagnostics. A provider-independent C++ core owns session lifecycle rules. Provider-specific authentication, catalog, launch, and signaling code must stay behind the CloudProvider interface.

## Runtime layers

1. Samsung Tizen WGT shell: application lifecycle, remote keys, pointer events, diagnostics, and TV display layout.
2. C++17 core: session state machine and provider contracts. It is host-buildable so state and policy tests do not need a TV.
3. Provider adapter: a GeForce NOW implementation may be connected only through an NVIDIA-authorized integration.
4. Media boundary (future): a platform sink for negotiated video/audio formats, with explicit capability checks and bounded queues.
5. Input boundary (future): remote, USB HID, and supported gamepad events normalized into a provider-neutral input model.

## No Chromium browser experience

The WGT does not launch a Chromium executable or expose browser chrome inside its own UI. Its official-GFN action uses Tizen Application Control to request opening play.geforcenow.com in the TV's registered external browser. Browser compatibility is not guaranteed. The WGT itself still runs under Samsung's supplied Tizen Web Runtime; bypassing the WRT is not possible for a WGT.

## Session state machine

Idle -> CheckingProvider -> ProviderReady / ProviderBlocked
ProviderReady -> Authenticating -> ProviderReady
ProviderReady -> Launching -> Negotiating -> Streaming
Streaming -> Reconnecting -> Streaming
Streaming / Reconnecting -> Stopping -> Idle
Any active stage may enter Failed and then return to Idle.

Only legal state transitions are accepted by SessionController. No provider-specific protocol is placed in the core.

## Provider contract

CloudProvider is intentionally small: capabilities, sign-in, library refresh, game launch, and stop. The current GfnProviderUnavailable implementation reports every GFN capability as false and fails closed. It is not a mock server and does not fabricate a successful login or session.

## Media and input contracts (next implementation stage)

Before selecting a codec or transport, the authorized client integration must provide documented details for:
- video codec/profile/level and packet framing;
- audio codec, sample format, clock rate, channels, and packet timing;
- transport establishment, congestion/loss feedback, and reconnect;
- controller, keyboard, mouse, and text-input message formats;
- required Tizen permissions, supported TV model range, and licensing terms.

The platform media sink must then be validated on the actual UA32T4310BKXXL TV. A host-side unit test cannot prove EMSS decoder compatibility or real-world latency.

## Build strategy

Host CI compiles and tests the C++ core with standard CMake. Tizen packaging is a separate signed step because the Tizen SDK and a developer-owned signing profile are required. The repository never checks in signing keys or certificates.
