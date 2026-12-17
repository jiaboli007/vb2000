// Copyright (C) 2018 Jiabo Li, Brian Duke, and Roy McWeeny
// GPL-3.0-or-later, see COPYING.
#include "integrals/integral_engine.hpp"

#include <cstdio>
#include <cstdlib>

namespace vb2000 {

namespace {
std::unique_ptr<IntegralEngine>& current() {
    static std::unique_ptr<IntegralEngine> engine;
    return engine;
}
}  // namespace

std::unique_ptr<IntegralEngine> createIntegralEngine(const std::string& name) {
    if (name == "hondo") return createHondoEngine();
    if (name == "hondo-cached") return createCachedEngine(createHondoEngine());
    return nullptr;
}

IntegralEngine& integralEngine() {
    auto& e = current();
    if (!e) {
        const char* env = std::getenv("VB2000_INTEGRALS");
        std::string name = env && *env ? env : "hondo";
        e = createIntegralEngine(name);
        if (!e) {
            std::fprintf(stderr, "VB2000: unknown integral engine '%s'\n", name.c_str());
            std::exit(1);
        }
    }
    return *e;
}

void setIntegralEngine(std::unique_ptr<IntegralEngine> engine) { current() = std::move(engine); }

void releaseIntegralEngine() {
    if (current()) current()->finish();
    current().reset();
}

}  // namespace vb2000
