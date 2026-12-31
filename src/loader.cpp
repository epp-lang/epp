#include "loader.hpp"

#include <dlfcn.h>

#include <cstdlib>
#include <stdexcept>

void loadLibrary(const std::string& name, Registry& registry) {
    const char* configured = std::getenv("EPP_PATH");
    std::string path = std::string(configured ? configured : "libs") + "/" + name + ".so";
    void* handle = dlopen(path.c_str(), RTLD_NOW);
    if (!handle) throw std::runtime_error("cannot load library " + name + ": " + dlerror());
    auto entry = reinterpret_cast<void (*)(Registry&)>(dlsym(handle, "epp_register"));
    if (!entry) throw std::runtime_error(name + " is not an E++ library");
    entry(registry);
}
