# OpenGecloud

An independent Samsung Tizen TV cloud-gaming client foundation, targeting Tizen 5.5-class devices.

**This repository is an original implementation.** It does not vendor or copy OpenXCloud source files. It uses publicly observable architectural ideas—an isolated provider boundary, a native-style C++ core, a low-latency media output boundary, and a TV-focused input shell—as design guidance.

## Current scope

- TV-first WGT shell; no desktop-browser tabs, address bar, or Chromium browser UI.
- Small C++17 session core with a testable state machine.
- Explicit cloud-provider interface; GFN integration is isolated behind that interface.
- TV remote, pointer, and Gamepad API capability diagnostics.
- Reproducible host CI and a Tizen packaging script that uses the installed Samsung/Tizen SDK signing profile.

## Important platform and GFN limits

A Tizen WGT runs inside Samsung's system Tizen Web Runtime. OpenGecloud does not launch or bundle a Chromium browser, and it does not load play.geforcenow.com as a browser page. However, a WGT cannot remove the system runtime underneath it. A truly non-Web-Runtime native app would be a different Tizen application type and toolchain.

NVIDIA's public GeForce NOW SDK documentation describes game/application integration, account linking, and host-app/deep-link launch workflows. The published SDK repository lists Windows x86/x64 and Linux x64 as supported build platforms; it does not document a Tizen consumer-stream receiver API. Therefore this repository does not invent GFN login endpoints, private signaling messages, session tokens, or stream protocols. The GFN provider currently reports that an approved Tizen-compatible consumer-client integration is not configured. A real GFN session implementation can only be added against NVIDIA-authorized documentation/access.

Official references:
- [NVIDIA GeForce NOW Developer Platform](https://developer.nvidia.com/industries/game-development/geforce-now)
- [NVIDIA GeForceNOW-SDK](https://github.com/NVIDIAGameWorks/GeForceNOW-SDK)
- [NVIDIA SDK access request](https://developer.nvidia.com/geforce-now-sign-form)

## Build the core (Linux / macOS / Windows with CMake)

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel
    ctest --test-dir build --output-on-failure

## Package the TV shell

Install Samsung/Tizen Studio and create a signing profile first. Then run:

    TIZEN_PROFILE="your-signing-profile" ./scripts/package-tizen.sh

The script creates a signed WGT only when the Tizen CLI and the named signing profile are available. GitHub CI validates the independent C++ core and shell sources; it does not claim to produce a Samsung-signed WGT.

## Repository map

- src/core/ — provider-agnostic session state machine.
- src/provider/gfn/ — explicit, safe "not configured" provider until authorized integration is available.
- include/opengecloud/ — stable interfaces and value types.
- tizen/app/ — TV WGT shell, remote-key handling, and diagnostics UI.
- docs/ — design decisions and integration gates.
- tests/ — host unit tests.

## Status

The current commit is a buildable foundation, not a working GFN streaming client. Real sign-in, library retrieval, session provisioning, media transport, hardware decode, audio, and controller forwarding remain unimplemented pending an authorized client integration and physical-TV validation.
