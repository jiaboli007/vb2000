// Settings and the shared worker pool for the parallel algebrant calculation.
//
//   VB2000_THREADS                 threads to use (default: the number of performance cores on macOS,
//                                  otherwise the number of hardware threads; 1 = serial)
//   VB2000_NODE_TASKS_PER_THREAD   tasks per thread a node list is cut into (default 8)
//   VB2000_PARALLEL_MIN_COST_MS    node lists estimated to take less serial time than this stay serial
//                                  (default 100)
//   VB2000_PARALLEL_DEBUG          set to anything: report every parallel node list on stderr
//   VB2000_PARALLEL_MEMORY_MB      memory the extra threads may use for private workspaces
//                                  (default: what is left of 80 % of the physical memory)
#pragma once

#include "core/task_pool.hpp"

#include <cstddef>
#include <cstdint>

namespace vb2000 {

struct ParallelSettings {
    unsigned threads = 1;
    unsigned tasks_per_thread = 8;
    double min_cost_ms = 100.0;
    int64_t memory_mb = 0;   // 0: derive from the physical memory
    bool debug = false;
};

// Read once from the environment; an invalid value is reported and ends the program.
const ParallelSettings& parallelSettings();

// Created on first use with parallelSettings().threads threads.
TaskPool& parallelPool();

// Bytes of physical memory, or 0 if unknown.
uint64_t physicalMemoryBytes();

}  // namespace vb2000
