#include "opengecloud/core/session_controller.hpp"
#include "opengecloud/provider/gfn_provider.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {
void require(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}
}

int main() {
    using namespace opengecloud;
    SessionController controller;
    require(controller.state() == SessionState::Idle, "initial state is Idle");
    require(controller.transition(SessionState::CheckingProvider).ok(), "Idle -> CheckingProvider");
    require(controller.transition(SessionState::ProviderBlocked).ok(), "CheckingProvider -> ProviderBlocked");
    require(!controller.transition(SessionState::Streaming).ok(), "blocked provider cannot stream");
    require(controller.transition(SessionState::Idle).ok(), "ProviderBlocked -> Idle");

    GfnProviderUnavailable provider;
    require(std::string(provider.providerId()) == "nvidia-geforce-now", "stable provider id");
    const ProviderCapabilities caps = provider.capabilities();
    require(!caps.signIn && !caps.gameLibrary && !caps.launchGame && !caps.receiveStream,
            "unavailable provider must not advertise capabilities");
    const Status signIn = provider.beginSignIn();
    require(!signIn.ok(), "sign-in fails closed");
    require(signIn.code == ErrorCode::NotConfigured, "failure is NotConfigured");
    std::cout << "OpenGecloud core tests passed.\n";
    return EXIT_SUCCESS;
}
