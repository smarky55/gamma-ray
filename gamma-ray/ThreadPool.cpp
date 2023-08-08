#include "ThreadPool.h"

gamma::ThreadPool::ThreadPool(size_t numWorkers) : m_shouldStop(false) {
  m_workers.reserve(numWorkers);
  try {
    for (size_t i = 0; i < numWorkers; ++i) {
      m_workers.emplace_back(&ThreadPool::workerFunc, this);
    }
  } catch (...) {
    {
      std::lock_guard lock(m_queueMutex);
      m_shouldStop = true;
    }
    m_queueNotification.notify_all();
    for (auto& worker : m_workers) {
      if (worker.joinable()) {
        worker.join();
      }
    }
    throw;
  }
}

gamma::ThreadPool::~ThreadPool() {
  {
    std::lock_guard lock(m_queueMutex);
    m_shouldStop = true;
  }
  m_queueNotification.notify_all();
  for (auto& worker : m_workers) {
    if (worker.joinable()) {
      worker.join();
    }
  }
}

void gamma::ThreadPool::workerFunc() {
  while (true) {
    std::function<void()> task;
    {
      std::unique_lock lock(m_queueMutex);
      // loop for spurious wakeup
      while (m_taskQueue.empty()) {
        if (m_shouldStop) {
          return;
        }
        m_queueNotification.wait(lock);
      }
      task = std::move(m_taskQueue.front());
      m_taskQueue.pop();
    }
    task();
  }
}
