#include "thread_pool.h"
#include<iostream>
ThreadPool::ThreadPool(size_t pool_len){
    for(size_t i=0;i<pool_len;i++){
        works.emplace_back([this]{
            while(true){
                function<void()> task;
                {
                    unique_lock<mutex> lock(this->queue_mutex);
                    conditions.wait(lock,[this]{
                        return this->stop||!this->tasks.empty();
                    });
                    if(this->stop||this->tasks.empty()) return;
                    task=move(tasks.front());
                    this->tasks.pop();
                }
                task();
            }
        })
    }
}
ThreadPool::enqueue(function<void()> task){
    {
        unique_lock<mutex> lock(this->queue_mutex);
        if (this->stop) {
            throw runtime_error("enqueue on stopped ThreadPool");
        }
        tasks.emplace(move(task));
    }
    conditions.notify_one();
}
ThreadPool::~ThreadPool(){
    stop();
}
ThreadPool::stop(){
    {
        unique_lock<mutex> lock(this->queue_mutex);
        this->stop=false;
    }
    conditions.notify_all();
    for(work:this->works){
        if(work.joinable()) work.join();
    }
}