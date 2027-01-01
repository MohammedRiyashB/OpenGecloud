# NVIDIA GFN Runtime SDK probe

This is an optional developer-side integration test for NVIDIA's GeForce NOW Runtime SDK 5.0. It uses NVIDIA's own GfnRuntimeSdk_Wrapper.c from a separately downloaded SDK distribution; OpenGecloud does not copy or redistribute NVIDIA SDK files.

## What it verifies

- Initializes the NVIDIA Runtime SDK.
- Calls GfnCloudCheck to determine whether the current process is running inside a GFN game seat.
- Only when running inside GFN, calls GfnGetClientInfo and reports the GFN-reported client OS enum, country, and reported average RTT.
- Shuts the SDK down.

It does not log into a consumer GFN account, enumerate the consumer game library, launch a consumer stream, receive video/audio, or control the GFN client.

## Platform

The public NVIDIA SDK 5.0 package documents Windows x86/x64 and Linux x64. This probe is intentionally configured for Linux x64 only. It is not built for Samsung Tizen, ARM32, WebAssembly, or the OpenGecloud TV WGT.

The SDK's gfnTizen value is an enum member in GfnOsType, used to describe the client device reported to a game running inside GFN. It does not mean the Runtime SDK can be compiled as a Tizen client.

## Build

1. Download the official NVIDIA GeForceNOW-SDK distribution and review/accept its EULA.
2. Install CMake 3.27 or newer and a Linux x64 C toolchain.
3. Configure and build:

       cmake -S integrations/nvidia/gfn_runtime_probe -B build/gfn-runtime-probe -DGFN_SDK_ROOT=/absolute/path/to/GeForceNOW-SDK
       cmake --build build/gfn-runtime-probe --parallel

4. Run the executable in an environment with NVIDIA's GFN Runtime SDK library installed. A normal PC is not a GFN game seat; the probe will report that Cloud Check is false or unavailable there.

On a GFN game seat, the SDK wrapper loads the runtime component provided by NVIDIA. Do not copy GfnSdk.so from a game seat or ship it with OpenGecloud.

## Important

This probe demonstrates the game/application-side Runtime SDK. It is not a GeForce NOW client SDK or stream receiver.
