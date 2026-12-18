#include "core/task_pool.hpp"

namespace vb2000 {

TaskPool::TaskPool(unsigned threads) : threads_(threads < 1 ? 1 : threads) {
    try {
        for (unsigned i = 1; i < threads_; ++i) workers_.emplace_back(&TaskPool::worker, this, i);
    } catch (...) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            stopping_ = true;
        }
        start_.notify_all();
        for (auto& thread : workers_) thread.join();
        throw;
    }
}

TaskPool::~TaskPool() {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        stopping_ = true;
    }
    start_.notify_all();
    for (auto& thread : workers_) thread.join();
}

void TaskPool::participate(Job& job, unsigned index) {
    if (index >= job.participants) return;
    for (;;) {
        const int64_t task = job.next.fetch_add(1, std::memory_order_relaxed);
        if (task >= job.tasks) return;
        if (!job.failed.load(std::memory_order_relaxed)) {
            try {
                (*job.work)(task, index);
            } catch (...) {
                std::lock_guard<std::mutex> lock(job.error_mutex);
                if (!job.error) job.error = std::current_exception();
                job.failed.store(true, std::memory_order_relaxed);
            }
        }
        if (job.finished.fetch_add(1, std::memory_order_acq_rel) + 1 == job.tasks) {
            // Taking the mutex orders this wake-up after the waiter's predicate check.
            { std::lock_guard<std::mutex> lock(mutex_); }
            done_.notify_all();
        }
    }
}

void TaskPool::worker(unsigned index) {
    std::unique_lock<std::mutex> lock(mutex_);
    uint64_t seen = 0;
    for (;;) {
        start_.wait(lock, [&] { return stopping_ || generation_ != seen; });
        if (stopping_) return;
        seen = generation_;
        // A worker that wakes after the region has finished finds no job or no unclaimed task.
        std::shared_ptr<Job> job = job_;
        lock.unlock();
        if (job) participate(*job, index);
        lock.lock();
    }
}

void TaskPool::run(int64_t tasks, unsigned participants,
                   const std::function<void(int64_t, unsigned)>& work) {
    if (tasks <= 0) return;
    auto job = std::make_shared<Job>();
    job->work = &work;
    job->tasks = tasks;
    job->participants = participants < 1 ? 1 : participants;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        job_ = job;
        ++generation_;
    }
    if (job->participants > 1) start_.notify_all();
    participate(*job, 0);
    {
        std::unique_lock<std::mutex> lock(mutex_);
        done_.wait(lock, [&] { return job->finished.load(std::memory_order_acquire) == tasks; });
        job_.reset();
    }
    if (job->error) std::rethrow_exception(job->error);
}

}  // namespace vb2000
