// Splits the node list of one algebrant tree into tasks that can run concurrently.
//
// The nodes of a tree are evaluated in order. A node with input rank r reads the level that the
// latest earlier non-terminal node with output rank r wrote (its "producer"); a node with input
// rank 0 starts from the constant level. Terminal nodes only read. A task is a contiguous range
// of nodes; before it starts, a thread must also evaluate the producers (and their producers)
// that lie before the range, so that the levels the range reads are in its private workspace.
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace vb2000 {

struct PlanNode {
    int rank_in;      // rank of the level the node reads (0: none)
    int rank_out;     // rank of the level the node writes (terminal nodes: the full rank)
    bool terminal;    // true: only accumulates, writes no level
    double cost;      // estimated time, any consistent unit
};

struct NodeTask {
    int64_t first = 0, last = 0;       // node range [first, last), 0-based
    std::vector<int64_t> prerequisites;  // non-terminal nodes before `first`, ascending
    double cost = 0.0;                  // range plus prerequisites
};

struct NodePlan {
    std::vector<NodeTask> tasks;                 // in node order
    std::vector<std::vector<std::size_t>> slots; // tasks of each slot, in the order the slot runs them
    double serial_cost = 0.0;                    // all nodes once
    double planned_cost = 0.0;                   // all tasks including repeated prerequisites
    double busiest_slot_cost = 0.0;
};

// Deals items out to `slots` slots, the most expensive first, each to the slot with the least work so
// far (ties: the lowest slot). The items of a slot are in ascending order. Depends only on its arguments.
std::vector<std::vector<std::size_t>> dealByCost(const std::vector<double>& cost, unsigned slots);

// Cuts the list into about `tasks_wanted` tasks and deals them out to `slots` slots (largest task
// first, to the least loaded slot). The result depends only on the arguments, so a slot always
// receives the same tasks and a run is reproducible. Empty plan (no tasks) if the list is not a
// valid tree or has no work to share.
NodePlan planNodeTasks(const std::vector<PlanNode>& nodes, unsigned tasks_wanted, unsigned slots);

}  // namespace vb2000
