# NVIDIA GeForce NOW SDK 5.0 — source audit

Audit snapshot: NVIDIA repository NVIDIAGameWorks/GeForceNOW-SDK, branch master, commit 3194e9e6b0d806be7f46fb0f7f5050dd69dbcd96, published release 5.0 (2026-10-05). The checked-in API header identifies the SDK build as 5.0.0.39012467.

## Executive finding

The public repository is the GeForce NOW Runtime SDK for game developers, publishers, and launcher/application partners. It provides game-seat detection, client/session information, callbacks, partner messaging, UI/input hints, lifecycle requests, account-linking integration documentation, and GFN game deep links.

It is not a general-purpose consumer streaming client SDK. It does not expose a documented API for a third-party Tizen application to sign in to a consumer NVIDIA account, query the normal consumer GFN library, provision a stream session, negotiate the consumer transport, receive H.264/HEVC/AV1 and audio packets, or send consumer-controller input.

The SDK does not contain a public consumer stream receiver pipeline that can replace the GFN client.

## SDK API inventory

The API-definition guide and C wrapper expose the following groups:

| Group | Public APIs / purpose | Execution context |
|---|---|---|
| Initialize / shutdown | GfnInitializeSdk, GfnShutdownSdk | Cloud and client-side initialization |
| Cloud detection | GfnIsRunningInCloud, GfnCloudCheck, GfnGetCloudType | Cloud and client; detects whether the app itself runs in GFN |
| Title availability | GfnIsTitleAvailable, GfnGetTitlesAvailable | GFN game seat |
| Client metadata | GfnGetClientIpV4, GfnGetClientLanguageCode, GfnGetClientCountryCode, GfnGetClientInfo | GFN game seat |
| Session metadata | GfnGetSessionInfo, GfnGetPartnerSecureData, GfnFree | GFN game seat |
| In-game UI/input hints | GfnSetEditBoxRegion, GfnClearEditBoxRegion, GfnSetActionZone | GFN game seat; lets the client adapt its UI/input experience |
| App/client communication | GfnSendMessage, GfnRegisterMessageCallback, GfnOpenURLOnClient | GFN game seat to connected GFN client |
| Application lifecycle | GfnRegisterExitCallback, GfnRegisterPauseCallback, GfnRegisterSaveCallback, GfnAppReady, GfnTerminateSession | GFN game seat |
| Session/client callbacks | GfnRegisterSessionInitCallback, GfnRegisterClientInfoCallback, GfnRegisterNetworkStatusCallback | GFN game seat |

The C wrapper also provides GfnGetTrustedCloud and GfnGetOpenCloud convenience functions around cloud-type detection. Wrapper naming differs slightly from the underlying Runtime C API (for example, GfnInitializeSdk wraps the runtime initialization API).

The SDK 5.0 release notes say the older GfnGetPartnerData is removed in favor of GfnGetPartnerSecureData. The old title setup/exit/install-callback APIs are also removed; title setup and teardown are handled by GFN.

A legacy comment in GfnSdk.h mentions a StartStream flow, but the Release 5.0 Runtime C API header, wrapper API reference and API-definition guide do not provide a documented consumer stream-start/receive API contract. That comment is not a supported client API specification.

## Cloud Check REST endpoint

The Cloud Check document also describes a REST bridge to the Runtime SDK. It is available inside GFN game-seat VMs only, at gfnsdk.nvgeforcenow.com:80, resolving to 127.255.255.254 within that environment. It accepts a nonce for attestation. The guide explicitly says attempts from non-GFN systems fail to resolve. It is not an endpoint a Samsung TV client can use to create a GFN stream.

## Deep links

The published deep-link format is:

https://play.geforcenow.com/games?game-id=<game-id>&utm_source=<source>&utm_campaign=<campaign>

The game ID and the utm_source and utm_campaign values are required; utm_medium, utm_term, and utm_content are optional.

A deep link opens the user's default browser and loads the official GFN web app's game-details page. The guide lists Chrome 77+ on Windows/macOS, Edge 91+ on Windows, and Yandex on Windows/macOS. It does not list Samsung Tizen 5.5. This project therefore generates documented links for compatible launcher environments but does not open them from the Tizen WGT.

## Account Linking and SSO

The account-linking guide describes publisher/platform account linking for SSO into the publisher's own game running inside GFN. It uses OIDC between NVIDIA Account Linking Services and the partner's identity provider/backend.

The GFN client initiates the linking/unlinking flow. A local partner client or partner web page cannot initiate the official account-linking flow because the GFN client and NVIDIA service own the nonce/authorization sequence. During a later game session, partner data can be supplied to the in-cloud game, which forwards it to its own partner backend. This is not an API for logging a TV user into a replacement GFN consumer client.

## Mobile touch and Tizen enum

The mobile-touch guide describes how a game running in the GFN cloud can use GfnGetClientInfo to discover whether the connected client is Android/iOS and adapt the in-game touch UI. The documented touch-client discussion centers on GFN's Android and iOS experiences.

The Runtime SDK header includes gfnTizen in the GfnOsType enumeration. That enum identifies a client OS reported to an in-cloud game. It is not a declaration that the SDK can be built on Tizen. The SDK Quick Start, root CMake build, API platform annotations, and samples document Windows x86/x64 and Linux x64. The wrapper source itself has Windows and Linux platform branches.

## Samples audited

The SDK's sample guide describes:
- CGameAPISample: cloud checks, callbacks, client/session metadata, partner data and action zones.
- CloudCheckAPI: direct SDK and REST cloud-check use.
- CubeSample: messages between an in-cloud app and the connected GFN client.
- OpenClientBrowser: an in-cloud app asks the GFN client to open a URL.
- PartnerDataAPI: retrieves partner secure data inside the game seat.
- PreWarmSample: app-ready/session-init and pre-warm lifecycle.
- SessionTerminationSample: graceful termination from the in-cloud app.

These samples are game-seat/launcher integration samples, not client stream receiver examples.

## License implications

The SDK repository includes an NVIDIA EULA, not a permissive open-source license. The EULA restricts standalone distribution and permits distribution only as part of a developer's own application subject to its conditions. It also restricts source modifications and imposes additional terms. OpenGecloud therefore does not vendor NVIDIA headers, wrapper sources, binaries, or sample assets. Developers must obtain the SDK directly from NVIDIA and follow its EULA before building the optional probe.

## OpenGecloud decision

1. Keep the Tizen WGT, C++ core, media boundary, and input boundary independent of the NVIDIA Runtime SDK.
2. Add an optional Linux x64 SDK probe that uses the separately downloaded NVIDIA SDK wrapper to exercise GfnInitializeSdk, GfnCloudCheck, and (only in a GFN seat) GfnGetClientInfo.
3. Add a standards-safe GFN deep-link builder for compatible external launcher environments; do not route the Tizen 5.5 WGT through Chromium 69.
4. Keep the actual consumer GFN provider blocked until NVIDIA supplies a documented and authorized consumer-client API/SDK that explicitly supports the target Tizen environment.

## Primary source files

- SDK README: https://github.com/NVIDIAGameWorks/GeForceNOW-SDK/blob/master/README.md
- API definitions: https://github.com/NVIDIAGameWorks/GeForceNOW-SDK/blob/master/doc/GfnSdk-API-Definitions.md
- Cloud API: https://github.com/NVIDIAGameWorks/GeForceNOW-SDK/blob/master/doc/GfnSdk-Cloud-API.md
- Deep linking: https://github.com/NVIDIAGameWorks/GeForceNOW-SDK/blob/master/doc/GfnSdk-Deep-Linking.md
- Account linking / SSO: https://github.com/NVIDIAGameWorks/GeForceNOW-SDK/blob/master/doc/GfnSdk-Account-Linking-SSO.md
- Mobile touch: https://github.com/NVIDIAGameWorks/GeForceNOW-SDK/blob/master/doc/GfnSdk-Mobile-Touch-Integration.md
- Runtime C API: https://github.com/NVIDIAGameWorks/GeForceNOW-SDK/blob/master/include/GfnRuntimeSdk_CAPI.h
- Wrapper API: https://github.com/NVIDIAGameWorks/GeForceNOW-SDK/blob/master/include/GfnRuntimeSdk_Wrapper.h
- NVIDIA EULA: https://github.com/NVIDIAGameWorks/GeForceNOW-SDK/blob/master/LICENSE
