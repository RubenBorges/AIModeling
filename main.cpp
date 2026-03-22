#include <iostream>
#include <openvino/core/version.hpp>

int main() {
    const ov::Version version = ov::get_openvino_version();

    std::cout << version.description << '\n';
    std::cout << "Version: "
              << OPENVINO_VERSION_MAJOR << '.'
              << OPENVINO_VERSION_MINOR << '.'
              << OPENVINO_VERSION_PATCH << '\n';
    std::cout << "Build: " << version.buildNumber << '\n';

    return 0;
}