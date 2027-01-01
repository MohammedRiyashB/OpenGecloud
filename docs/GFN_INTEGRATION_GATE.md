# GeForce NOW integration gate

## Verified public information

NVIDIA's public GeForce NOW Developer Platform describes SDK functionality for games and applications, account linking, publisher workflows, and host-application/deep-link launch. The public GeForceNOW-SDK README says its documented build platforms are Windows x86/x64 and Linux x64 (Ubuntu 22 or newer).

Those public materials do not document a general-purpose API for an independent Tizen WGT to authenticate a consumer account, enumerate the normal GFN consumer library, provision a standard GFN session, and receive its media stream.

## Required before implementing a real provider

Obtain written NVIDIA authorization and the exact technical documentation that explicitly covers all of the following:

- third-party consumer-client access to the GFN service;
- permitted sign-in and account/session handling;
- game library and launch entitlements;
- session provisioning and signaling;
- supported transport and media packet formats;
- controller and keyboard/mouse input protocol;
- Tizen 5.5 / ARM32 / Samsung TV support, or an approved alternative client runtime;
- redistribution, branding, security, and compliance requirements.

A launcher deep link is not a media receiver API. The GFN SDK's game-runtime APIs are not, by themselves, a replacement for the official consumer client.

## Implementation rule

Do not scrape private service endpoints, replay undocumented authentication exchanges, hard-code session tokens, or guess signaling messages. Once an authorized API is supplied, implement it in a dedicated provider module and add protocol fixtures/tests without leaking credentials into logs.

Until then, the provider must remain NotConfigured and must not claim to connect.
