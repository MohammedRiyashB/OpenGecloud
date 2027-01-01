# NVIDIA SDK integration in OpenGecloud

## 1. Tizen WGT

The Tizen target remains independent. The public NVIDIA Runtime SDK does not document a Tizen build target. Do not add its runtime wrapper, Linux GfnSdk.so, or Windows DLL to the WGT/WASM output.

## 2. Supported-host Runtime SDK probe

The optional probe under integrations/nvidia/gfn_runtime_probe compiles against a separately downloaded NVIDIA SDK 5.0 distribution on Linux x64. It invokes the game/application-side Runtime SDK only. Use the command sequence in that directory's README.

The probe is a developer diagnostic. It does not implement GFN consumer login or streaming.

## 3. Deep links

buildGfnDeepLink implements NVIDIA's documented game-details URL and properly percent-encodes all query values. It only constructs a URL. A host application must decide whether it is running in one of NVIDIA's documented supported browser environments before opening it.

Do not use this helper to launch from the Tizen 5.5 WGT: NVIDIA's deep-link guide does not list Tizen and requires a supported browser newer than the TV's reported Chromium 69 runtime.

## 4. Account Linking

Do not implement local account-link initiation or store NVIDIA account credentials in OpenGecloud. The NVIDIA guide specifies that the GFN client owns the account-link initiation, authorization nonce, and redirect flow. Partner SSO requires a separately registered partner identity provider/backend arrangement with NVIDIA.

## 5. What is still required for a true OpenGecloud GFN client

NVIDIA would need to provide explicit written authorization and documentation for a consumer-client integration covering:
- customer authentication and account/session authorization;
- game library and entitlements;
- consumer session provisioning and signaling;
- transport, codec negotiation, packetization, congestion/recovery;
- video/audio receiving and client-side decoding requirements;
- controller, keyboard, mouse and text input;
- supported Samsung Tizen 5.5 / ARM32 / WGT runtime (or approved native alternative);
- SDK redistribution, signing, branding, and commercial terms.

A Runtime SDK, Cloud Check endpoint, publisher SSO flow, or deep link does not fill these receiver-side requirements.
