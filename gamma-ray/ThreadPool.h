#pragma once

#include <condition_variable>
#include <future>
#include <mutex>
#include <queue>
#include <thread>
#include <type_traits>

namespace gamma {
class ThreadPool {
 public:
  explicit ThreadPool(size_t numWorkers = std::thread::hardware_concurrency());
  ~ThreadPool();

  template <class F, class... Args>
  auto enqueue(F&& f, Args&&... args) -> std::future<decltype(f(args...))> {
    using return_type = decltype(f(args...));
    auto task = std::make_shared<std::packaged_task<return_type()>>(
        std::bind(std::forward<F>(f), std::forward<Args>(args)...));
    std::future<return_type> res = task->get_future();
    {
      std::unique_lock<std::mutex> lock(m_queueMutex);
      m_taskQueue.emplace([task]() { (*task)(); });
    }
    m_queueNotification.notify_one();
    return res;
  }

  ThreadPool(const ThreadPool& other) = delete;
  ThreadPool(ThreadPool&& other) noexcept = delete;
  ThreadPool& operator=(const ThreadPool& other) = delete;
  ThreadPool& operator=(ThreadPool&& other) noexcept = delete;

 private:
  void workerFunc();

  std::queue<std::function<void()>> m_taskQueue;
  std::mutex m_queueMutex;
  std::condition_variable m_queueNotification;
  std::vector<std::thread> m_workers;
  bool m_shouldStop;
};
}  // namespace gamma

