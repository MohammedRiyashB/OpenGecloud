#include "opengecloud/input/input_router.hpp"

#include <cstdlib>
#include <iostream>

int main() {
    using namespace opengecloud;
    InputRouter router;
    router.observe(InputEvent{InputKind::Key, 16, 0.0F, 0.0F, true});
    router.observe(InputEvent{InputKind::MouseButton, 1, 0.0F, 0.0F, true});
    router.observe(InputEvent{InputKind::GamepadButton, 0, 0.0F, 0.0F, true});
    router.observe(InputEvent{InputKind::GamepadAxis, 0, 0.7F, 0.0F, true});

    if (router.heldControlCount() != 3) {
        std::cerr << "Expected three held digital controls.\n";
        return EXIT_FAILURE;
    }

    const auto releases = router.releaseAll();
    if (releases.size() != 3 || router.heldControlCount() != 0) {
        std::cerr << "releaseAll did not clear held controls.\n";
        return EXIT_FAILURE;
    }
    for (const InputEvent& event : releases) {
        if (event.pressed) {
            std::cerr << "releaseAll emitted a pressed event.\n";
            return EXIT_FAILURE;
        }
    }

    std::cout << "OpenGecloud input tests passed.\n";
    return EXIT_SUCCESS;
}
