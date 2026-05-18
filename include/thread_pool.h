#ifndef THREAD_POOL_H
#define THREAD_POOL_H
#include<thread>
#include<functional>
#include<queue>
#include<mutex>
#include<vector>
using namespace std;
class ThreadPool{
private:
    vector<thread> works;
    queue<function<void()>> tasks;
    mutex queue_mutex;
    condition_variable conditions;
    atomic<bool> stop(false);
public:
    ThreadPool(size_t pool_len);
    ~ThreadPool();
    void enqueue(function<void()> task);
    void stop();
}
#endif