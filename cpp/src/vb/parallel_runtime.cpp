#include "vb/parallel_runtime.hpp"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <thread>

#include <unistd.h>
#ifdef __APPLE__
#include <sys/sysctl.h>
#endif

namespace vb2000 {
namespace {

[[noreturn]] void invalid(const char* name, const char* expectation) {
    std::fprintf(stderr, "%s must be %s\n", name, expectation);
    std::exit(EXIT_FAILURE);
}

// Integer in [min, max] from the environment, or `fallback` if the variable is not set.
int64_t integerSetting(const char* name, int64_t fallback, int64_t min, int64_t max) {
    const char* text = std::getenv(name);
    if (!text) return fallback;
    char expectation[96];
    std::snprintf(expectation, sizeof expectation, "an integer between %lld and %lld",
                  static_cast<long long>(min), static_cast<long long>(max));
    if (*text < '0' || *text > '9') invalid(name, expectation);
    errno = 0;
    char* end;
    const long long value = std::strtoll(text, &end, 10);
    if (errno || *end || value < min || value > max) invalid(name, expectation);
    return value;
}

unsigned defaultThreads() {
#ifdef __APPLE__
    // The efficiency cores slow a memory-bound loop down more than they help.
    int performance_cores = 0;
    size_t size = sizeof performance_cores;
    if (sysctlbyname("hw.perflevel0.logicalcpu", &performance_cores, &size, nullptr, 0) == 0 &&
        performance_cores > 0)
        return static_cast<unsigned>(performance_cores);
#endif
    unsigned detected = std::thread::hardware_concurrency();
    return detected ? detected : 1;
}

ParallelSettings readSettings() {
    ParallelSettings s;
    s.threads = static_cast<unsigned>(integerSetting("VB2000_THREADS", defaultThreads(), 1, 1024));
    s.tasks_per_thread = static_cast<unsigned>(integerSetting("VB2000_NODE_TASKS_PER_THREAD", 8, 1, 1024));
    s.min_cost_ms = static_cast<double>(integerSetting("VB2000_PARALLEL_MIN_COST_MS", 100, 0, 1000000000));
    s.memory_mb = integerSetting("VB2000_PARALLEL_MEMORY_MB", 0, 0, int64_t(1) << 40);
    s.debug = std::getenv("VB2000_PARALLEL_DEBUG") != nullptr;
    return s;
}

}  // namespace

const ParallelSettings& parallelSettings() {
    static const ParallelSettings settings = readSettings();
    return settings;
}

TaskPool& parallelPool() {
    static TaskPool pool(parallelSettings().threads);
    return pool;
}

uint64_t physicalMemoryBytes() {
    const long pages = sysconf(_SC_PHYS_PAGES), page_size = sysconf(_SC_PAGESIZE);
    return pages > 0 && page_size > 0 ? static_cast<uint64_t>(pages) * static_cast<uint64_t>(page_size) : 0;
}

}  // namespace vb2000
