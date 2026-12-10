#include <iostream>
#include <string>
#include <thread>
#include <mutex>
#include <condition_variable>

#include <stop_token>
#include <vector>
#include <queue>
#include <conio.h>

#include <future>

int calculate() {
  std::this_thread::sleep_for(std::chrono::milliseconds(1000));
  return 100 * 1000;
}


void work(std::promise<int> promise) {
  int res{ 210000 };

  promise.set_value(res);
}

int main() {
  
  std::future<int> res{ std::async(
      std::launch::async,
      calculate)
  };

  std::cout << res.get() << '\n';
  
  std::promise<int> promise{};
  std::future<int> future2{ promise.get_future() };

  std::thread t{ work, std::move(promise) };

  std::cout << future2.get() << '\n';

  t.join();
  return 0;
}

// !token.stop_requested()

/*template<typename T>
struct concurrentQueue {
  void push(T value) {
    std::unique_lock<std::mutex> lg{ m };
    q.push_back(std::move(value));
    lg.unlock();
    cv.notify_one();
  }

  bool empty() const {
    std::lock_guard<std::mutex> lg{ m };
    return q.empty();
  }

  T pop() {
    std::unique_lock<std::mutex> lg{ m };
    cv.wait(lg, [&]() {
          return !q.empty();
        });
    T result{ q.front() };
    q.pop_front();
    return result;
  }

  private:
    mutable std::mutex m{};
    std::deque<T> q{};
    std::condition_variable cv{};
};

int main() {
  concurrentQueue<int> q{};
  std::thread threadF{
    [&q]() {
      for(size_t i{ 0 }; i < 20; i++) {
        q.push(67);
      }
    }
  };
  
  std::thread threadS{
    [&q]() {
      for(size_t i{ 0 }; i < 20; i++) {
        std::cout << q.pop() << '\n';
      }
    }
  };

  threadF.join();
  threadS.join();
  return 0;
}*/
