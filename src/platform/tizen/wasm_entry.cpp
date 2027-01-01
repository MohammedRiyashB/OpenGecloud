#include "opengecloud/core/session_controller.hpp"
#include "opengecloud/provider/gfn_provider.hpp"

namespace {
opengecloud::SessionController sessionController;
}

extern "C" int ocg_session_state() {
    return static_cast<int>(sessionController.state());
}

extern "C" int ocg_provider_ready() {
    opengecloud::GfnProviderUnavailable provider;
    return provider.capabilities().receiveStream ? 1 : 0;
}

int main() {
    return 0;
}
