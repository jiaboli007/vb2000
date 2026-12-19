#include "vb/node_plan.hpp"

#include <algorithm>
#include <cstddef>
#include <numeric>
#include <unordered_set>

namespace vb2000 {
namespace {

// Producer of every node, or -2 if it has none although it needs one.
bool findProducers(const std::vector<PlanNode>& nodes, std::vector<int64_t>& producer) {
    int max_rank = 0;
    for (const PlanNode& n : nodes) max_rank = std::max({max_rank, n.rank_in, n.rank_out});
    std::vector<int64_t> latest(static_cast<std::size_t>(max_rank) + 1, -1);
    producer.assign(nodes.size(), -1);
    for (std::size_t q = 0; q < nodes.size(); ++q) {
        const PlanNode& n = nodes[q];
        if (n.rank_in < 0 || n.rank_out < 0) return false;
        if (n.rank_in > 0) {
            producer[q] = latest[static_cast<std::size_t>(n.rank_in)];
            if (producer[q] < 0) return false;
        }
        if (!n.terminal) latest[static_cast<std::size_t>(n.rank_out)] = static_cast<int64_t>(q);
    }
    return true;
}

// Producers outside [first, last) that the nodes of the range need, ascending.
std::vector<int64_t> prerequisitesOf(const std::vector<int64_t>& producer, int64_t first, int64_t last) {
    std::unordered_set<int64_t> seen;
    for (int64_t q = first; q < last; ++q) {
        for (int64_t p = producer[static_cast<std::size_t>(q)]; p >= 0 && p < first; p = producer[static_cast<std::size_t>(p)]) {
            if (!seen.insert(p).second) break;   // the rest of this chain is already collected
        }
    }
    std::vector<int64_t> result(seen.begin(), seen.end());
    std::sort(result.begin(), result.end());
    return result;
}

}  // namespace

std::vector<std::vector<std::size_t>> dealByCost(const std::vector<double>& cost, unsigned slots) {
    std::vector<std::size_t> by_cost(cost.size());
    std::iota(by_cost.begin(), by_cost.end(), std::size_t(0));
    std::stable_sort(by_cost.begin(), by_cost.end(), [&](std::size_t a, std::size_t b) { return cost[a] > cost[b]; });
    std::vector<std::vector<std::size_t>> result(slots < 1 ? 1 : slots);
    std::vector<double> load(result.size(), 0.0);
    for (std::size_t item : by_cost) {
        const std::size_t slot = std::min_element(load.begin(), load.end()) - load.begin();
        result[slot].push_back(item);
        load[slot] += cost[item];
    }
    for (auto& items : result) std::sort(items.begin(), items.end());
    return result;
}

NodePlan planNodeTasks(const std::vector<PlanNode>& nodes, unsigned tasks_wanted, unsigned slots) {
    NodePlan plan;
    const int64_t n = static_cast<int64_t>(nodes.size());
    std::vector<int64_t> producer;
    if (n == 0 || tasks_wanted < 2 || slots < 1 || !findProducers(nodes, producer)) return plan;

    std::vector<double> prefix(static_cast<std::size_t>(n) + 1, 0.0);
    for (int64_t q = 0; q < n; ++q) prefix[q + 1] = prefix[q] + nodes[static_cast<std::size_t>(q)].cost;
    plan.serial_cost = prefix[static_cast<std::size_t>(n)];
    if (plan.serial_cost <= 0.0) return plan;

    // Cut near equal shares of the work, preferring cuts whose first nodes need little recomputation.
    auto recompute_cost = [&](int64_t cut) {
        const int64_t last = std::min<int64_t>(n, cut + 4);
        double cost = 0.0;
        for (int64_t p : prerequisitesOf(producer, cut, last)) cost += nodes[static_cast<std::size_t>(p)].cost;
        return cost;
    };
    const double share = plan.serial_cost / tasks_wanted;
    const int64_t window = std::max<int64_t>(1, static_cast<int64_t>(0.4 * static_cast<double>(n) / tasks_wanted));
    std::vector<int64_t> cuts{0};
    for (unsigned k = 1; k < tasks_wanted; ++k) {
        const int64_t ideal = std::lower_bound(prefix.begin(), prefix.end(), k * share) - prefix.begin();
        int64_t best = -1;
        double best_cost = 0.0;
        for (int64_t cut = std::max(cuts.back() + 1, ideal - window); cut <= std::min(n - 1, ideal + window); ++cut) {
            const double cost = recompute_cost(cut);
            if (best < 0 || cost < best_cost) { best = cut; best_cost = cost; }
        }
        if (best >= 0) cuts.push_back(best);
    }
    cuts.push_back(n);

    for (std::size_t i = 0; i + 1 < cuts.size(); ++i) {
        NodeTask task;
        task.first = cuts[i];
        task.last = cuts[i + 1];
        task.prerequisites = prerequisitesOf(producer, task.first, task.last);
        task.cost = prefix[static_cast<std::size_t>(task.last)] - prefix[static_cast<std::size_t>(task.first)];
        for (int64_t p : task.prerequisites) task.cost += nodes[static_cast<std::size_t>(p)].cost;
        plan.planned_cost += task.cost;
        plan.tasks.push_back(std::move(task));
    }
    std::vector<double> task_cost;
    for (const NodeTask& task : plan.tasks) task_cost.push_back(task.cost);
    plan.slots = dealByCost(task_cost, slots);
    for (const auto& tasks : plan.slots) {
        double load = 0.0;
        for (std::size_t task : tasks) load += plan.tasks[task].cost;
        plan.busiest_slot_cost = std::max(plan.busiest_slot_cost, load);
    }
    return plan;
}

}  // namespace vb2000
