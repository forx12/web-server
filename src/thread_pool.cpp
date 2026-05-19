#include "thread_pool.h"
#include<iostream>
#include<stdexcept>
ThreadPool::ThreadPool(size_t pool_len):ifstop(false){
    for(size_t i=0;i<pool_len;i++){
        works.emplace_back([this]{
            while(true){
                function<void()> task;
                {
                    unique_lock<mutex> lock(this->queue_mutex);
                    conditions.wait(lock,[this]{
                        return this->ifstop||!this->tasks.empty();
                    });
                    if(this->ifstop||this->tasks.empty()) return;
                    task=move(tasks.front());
                    this->tasks.pop();
                }
                task();
            }
        });
    }
}
void ThreadPool::enqueue(function<void()> task){
    {
        unique_lock<mutex> lock(this->queue_mutex);
        if (this->ifstop) {
            throw runtime_error("enqueue on stopped ThreadPool");
        }
        tasks.emplace(move(task));
    }
    conditions.notify_one();
}
ThreadPool::~ThreadPool(){
    stop();
}
void ThreadPool::stop(){
    {
        unique_lock<mutex> lock(this->queue_mutex);
        this->ifstop=true;
    }
    conditions.notify_all();
    for(thread &work:this->works){
        if(work.joinable()) work.join();
    }
}