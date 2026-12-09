#include <iostream>

#include <thread>
#include <condition_variable>
#include <future>
#include <mutex>

#include <functional>
#include <chrono>

#include <queue>
#include <vector>
#include <array>

constexpr char endl{ '\n' };
constexpr size_t maxThreads{ 4 };
using Func = std::function<void(void)>;

class Task {
 public:
    Task(const Func function) : function{ function } {}
    Func getFunction() { return function; }
 private:
    Func function{};
};


class Engine {
public:
    void pushTask(const Task);

    void start();
private:
    std::queue<Task> queueTasks{};
    std::array<std::thread, maxThreads> listThreads{};
    
    std::condition_variable cv{};
};

int calculate(int a, int b);
void wait();
void workWithData();
void funcWithException();
void workLong();

void clearConsole();

int main() {
    sint a{}, b{}, result{}, num{};
    std::string input{};
    const size_t size{ 5 };
    std::array<Func, size> arrFunc{
        [&a, &b, &result]() {
            result = calculate(a, b);
            },
        []() {
            wait();
            },
        []() {
            workWithData();
            },
        []() {
            funcWithException();
            },
        []() {
            workLong();
            }
        };
    std::vector<Task> tasks{};
    for(;;) {
        std::cout << "Enter number function, which you submit to queue Tasks:" << endl;
        std::cout << "Calculate(0)" << endl;
        std::cout << "Wait(1)" << endl;
        std::cout << "WorkWith Data(2)" << endl;
        std::cout << "FunctionWithException(3)" << endl;
        std::cout << "WorkLong(4)" << endl;

        std::cin >> input;
        if(input.size() > 1) {
            clearConsole();
            continue;
            }

        num = std::stoi(input);
        if(num > size) {
            clearConsole();
            continue;
            }
        if(num = 0) {
            std::cout << "Enter first number: " << endl;
            std::cin >> input;
            a = std::stoi(input);
            std::cout << "Enter second number: " << endl;
            std::cin >> input;
            b = std::stoi(input);

            tasks.emplace_back(Task(arrFunc[0]));
            clearConsole();
            continue;
            }
        tasks.emplace_back(Task(arrFunc[num]));
        clearConsole();
        }

    return 0;
}

int calculate(int a, int b) {
    return a + b;
    }
void wait() {
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    }
void workWithData() {}
void funcWithException() {}
void workLong() {}

void clearConsole() {
    std::cout << "\033[2J\033[H" << std::flush;
    }
