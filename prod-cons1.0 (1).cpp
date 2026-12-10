#include <iostream>
#include <string>
#include <thread>
#include <mutex>
#include <condition_variable>

#include <stop_token>
#include <vector>
#include <conio.h>

int main() {
  std::mutex mtxMessages{};
  std::mutex mtxConsole{};
  std::condition_variable cv{};

  std::vector<std::thread> threadsConsumers{};
  std::vector<std::string> mainMessages{};

  char in{};

  std::stop_source source{};
  std::stop_token stoken{ source.get_token() };
  
  auto empty{
    [&mainMessages]()->bool {
      return mainMessages.empty();
    }
  };
  auto more10{
    [&mainMessages]()->bool {
      return mainMessages.size() < 10;
    }
  };

  auto product{
    [&mtxMessages, &mainMessages, &more10, &cv, stoken](int id) {
      std::this_thread::sleep_for(std::chrono::milliseconds(1000));
      size_t count{};

      while(!stoken.stop_requested()) {
        std::string message{
          "Thread " + std::to_string(id) +
          " Message " + std::to_string(count) + "\n"
        };
        ++count;
        
        std::unique_lock<std::mutex> ul{ mtxMessages };
        mainMessages.emplace_back(message);
        ul.unlock();
        cv.notify_all();

        std::this_thread::sleep_for(std::chrono::milliseconds(20));
      }

    }
  };

  auto use{
    [&mtxMessages, &mainMessages, &mtxConsole, &empty, &cv, stoken](int id) {
      while(!stoken.stop_requested()) {
      std::vector<std::string> messages{};
	      
      std::unique_lock<std::mutex> ul{ mtxMessages };
      if(cv.wait_for(
        ul,
        std::chrono::milliseconds(500),
        [&empty]()->bool {
          return !empty();
        }
      )) {
        std::cout << "Data wasn't ready!\n";
	break;
      } else {
      for(auto& msg : mainMessages) {
        messages.emplace_back(std::move(msg));
      }
      mainMessages.clear();
      ul.unlock();

      for(const auto& msg : messages) {
        std::lock_guard<std::mutex> lg{ mtxConsole };
        std::cout << msg;

        std::this_thread::sleep_for(std::chrono::milliseconds(15));
      }

      std::this_thread::sleep_for(std::chrono::milliseconds(20));
      }
      }
    }
  };

  std::thread threadProducer1{ product, 1 };
  std::thread threadProducer2{ product, 2 };
  
  threadsConsumers.emplace_back(
    std::thread(use, 1)
  );
  threadsConsumers.emplace_back(
	  std::thread(use, 2)
	);
  while(in != 'e') {
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    if(_kbhit()) {
	    in = _getch();
    }
  }

  std::cout << "Stop!!!\n";
  source.request_stop();

  for(auto& th : threadsConsumers) {
    th.join();
  }

  threadProducer1.join();
  threadProducer2.join();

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
