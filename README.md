# OpenGecloud

An independent Samsung Tizen TV cloud-gaming client foundation, targeting Tizen 5.5-class devices.

**This repository is an original implementation.** It does not vendor or copy OpenXCloud source files. It uses a provider-independent C++ core, a TV-focused WGT shell, a WebAssembly build path, and explicit media/input boundaries.

## Current scope

- TV-first WGT shell; no desktop-browser tabs, address bar, or Chromium browser UI.
- C++17 session core with tested state transitions and digital input release handling.
- NVIDIA GFN deep-link URL builder for compatible external launcher environments.
- Optional Linux x64 probe for NVIDIA's separately downloaded GeForce NOW Runtime SDK 5.0.
- TV remote, pointer, and Gamepad API capability diagnostics.
- Reproducible host CI and a Tizen packaging script that uses the installed Samsung/Tizen SDK signing profile.

## Important NVIDIA SDK distinction

NVIDIA's public GeForceNOW-SDK 5.0 is a Runtime SDK for games, publishers, and launcher integrations. It provides in-GFN cloud checks, client/session metadata, callbacks, partner messages, app lifecycle hooks, publisher SSO integration guidance, and browser-based game deep links.

It does not document a general-purpose consumer-client API for a third-party Tizen app to sign into a consumer NVIDIA account, enumerate the standard GFN game library, provision a streaming session, negotiate the consumer transport, receive video/audio, or send gamepad input.

The NVIDIA SDK's published build platforms are Windows x86/x64 and Linux x64. The gfnTizen enum value in its header describes a client OS reported to a game running inside GFN; it does not make the Runtime SDK a Tizen build target. The published GFN deep-link flow opens the official GFN web application in a supported browser; Tizen 5.5 is not listed in its browser requirements.

OpenGecloud therefore keeps the Tizen client separate and uses Samsung Tizen's documented application-control API to request opening the official GFN website in the TV's registered browser. This is an official-client handoff, not a custom stream receiver. The TV browser may be unsupported (the user's Tizen 5.5 browser is Chromium 69, below NVIDIA's published Chrome 77 minimum). The optional Linux x64 NVIDIA Runtime SDK probe remains separate. OpenGecloud does not invent consumer login endpoints, private signaling messages, or stream protocols.

Read the full NVIDIA SDK 5.0 source audit (docs/NVIDIA_GFN_SDK_5.0_AUDIT.md) and integration design (docs/NVIDIA_GFN_SDK_INTEGRATION.md).

## Tizen runtime clarification

A Tizen WGT runs inside Samsung's system Tizen Web Runtime. OpenGecloud does not launch or bundle a Chromium browser and does not load play.geforcenow.com as a browser page. A WGT cannot remove the system runtime underneath it. A truly non-Web-Runtime native app would be a different Tizen application type and toolchain.

## Build the core

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel
    ctest --test-dir build --output-on-failure

## Optional NVIDIA Runtime SDK probe (Linux x64 only)

Download the official NVIDIA SDK separately and review/accept its EULA. Do not put NVIDIA SDK headers, wrapper sources, or binaries into this repository.

    cmake -S integrations/nvidia/gfn_runtime_probe -B build/gfn-runtime-probe -DGFN_SDK_ROOT=/absolute/path/to/GeForceNOW-SDK
    cmake --build build/gfn-runtime-probe --parallel
    ./build/gfn-runtime-probe/opengcloud_gfn_runtime_probe

Run this diagnostic in a GFN game-seat environment to check the in-cloud Runtime SDK. A normal computer is not a GFN game seat.

## Package the TV shell

Install Samsung/Tizen Studio and create a signing profile first. Then run:

    TIZEN_PROFILE="your-signing-profile" ./scripts/package-tizen.sh

For the optional C++ to WebAssembly step, install a compatible Emscripten SDK and run:

    ./scripts/build-tizen-wasm.sh

The Tizen SDK and developer-owned signing profile are required to produce a signed WGT. Host CI does not claim to create or sign a Samsung WGT.

## Repository map

- src/core/ — provider-agnostic session state machine.
- src/input/ — normalized digital input and release-all handling.
- src/provider/gfn/ — GFN provider gate and documented deep-link builder.
- include/opengecloud/ — stable interfaces, media/input contracts and provider contracts.
- tizen/app/ — TV WGT shell and device diagnostics.
- integrations/nvidia/ — opt-in NVIDIA Runtime SDK probe; licensed SDK files remain external.
- docs/ — NVIDIA SDK audit, architecture and integration gates.
- tests/ — host-side unit tests.

## Status

The C++ core and TV shell provide an official-website handoff, not a working GFN streaming client. The external browser's compatibility with NVIDIA GFN is not guaranteed. Real consumer sign-in, library retrieval, session provisioning, streaming transport, hardware decode, audio, and controller forwarding remain unimplemented pending an NVIDIA-authorized consumer-client integration and physical-TV validation.
