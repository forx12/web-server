#ifndef THREAD_POOL_H
#define THREAD_POOL_H
#include<thread>
#include<functional>
#include<queue>
#include<atomic>
#include<mutex>
#include<vector>
#include<condition_variable>
using namespace std;
class ThreadPool{
private:
    vector<thread> works;
    queue<function<void()>> tasks;
    mutex queue_mutex;
    condition_variable conditions;
    atomic<bool> ifstop;
public:
    ThreadPool(size_t pool_len);
    ~ThreadPool();
    void enqueue(function<void()> task);
    void stop();
};
#endif