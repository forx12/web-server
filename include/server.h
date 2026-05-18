#ifndef SERVER_H//服务器头文件
#define SERVER_H
#include "thread_pool.h"
#include <atomic>
#include <string>
#include <functional>
using namespace std;
class HttpServer{
private://包含服务器地址符、端口号、循环条件、默认文件地址、静态指针（为了修改running）
    int server_fd;           
    int port;               
    string web_root;   
    atomic<bool> running;  
    static HttpServer* instance;
    ThreadPool* thread_pool;
public:
    HttpServer(int port = 8095, const string& web_root = "./www");//构造函数，默认端口和文件地址
    ~HttpServer();//析构函数
    bool start();//服务器启动函数
    void stop();//停止服务器
    void run();//循环接入客户端
private:
    void handleClient(int client_fd);//客户端操作
    static void signalHandler(int signum);//信号接收函数
};
#endif