// Persistent worker threads that dynamically share the tasks of one parallel region.
//
// run() hands out the task indices 0 .. tasks-1; every participating thread, including the caller,
// repeatedly claims the next unclaimed task until none is left, so a slow thread only takes fewer
// tasks and never delays the others. The work function also receives the index of the thread that
// runs it (0 is the caller), which lets it use per-thread state. If a task throws, the remaining
// tasks are skipped and the first exception is rethrown from run().
//
// run() must be called from one thread at a time.
#pragma once

#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <exception>
#include <functional>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

namespace vb2000 {

class TaskPool {
public:
    explicit TaskPool(unsigned threads);
    ~TaskPool();
    TaskPool(const TaskPool&) = delete;
    TaskPool& operator=(const TaskPool&) = delete;

    unsigned threads() const { return threads_; }

    // Only the first `participants` threads (at least 1) take part in this region.
    void run(int64_t tasks, unsigned participants,
             const std::function<void(int64_t task, unsigned worker)>& work);

private:
    struct Job {
        const std::function<void(int64_t, unsigned)>* work = nullptr;
        int64_t tasks = 0;
        unsigned participants = 1;
        std::atomic<int64_t> next{0};
        std::atomic<int64_t> finished{0};
        std::atomic<bool> failed{false};
        std::mutex error_mutex;
        std::exception_ptr error;
    };

    void worker(unsigned index);
    void participate(Job& job, unsigned index);

    unsigned threads_;
    std::vector<std::thread> workers_;
    std::mutex mutex_;
    std::condition_variable start_, done_;
    std::shared_ptr<Job> job_;
    uint64_t generation_ = 0;
    bool stopping_ = false;
};

}  // namespace vb2000
