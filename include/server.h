#ifndef SERVER_H
#define SERVER_H
#include <atomic>
#include <string>
#include <functional>
using namespace std;
class HttpServer{
private:
    int server_fd;           
    int port;               
    string web_root;   
    atomic<bool> running;  
    static HttpServer* instance;
public:
    HttpServer(int port = 8095, const string& web_root = "./www");
    ~HttpServer();
    bool start();
    void stop();
    void run();
private:
    void handleClient(int client_fd);
    static void signalHandler(int signum);
};
#endif