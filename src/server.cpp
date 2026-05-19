#include "server.h"
#include "http_parser.h"
#include "response_builder.h"
#include "thread_pool.h"
#include <iostream>
#include <cstring>
#include <csignal>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
HttpServer* HttpServer::instance = nullptr;
HttpServer::HttpServer(int port, const string& web_root)//设置默认参数
    :server_fd(-1),port(port),web_root(web_root),running(false),thread_pool(nullptr){
        instance=this;
        const char* project_root = "/home/dev/webserver_stage2";
        if (chdir(project_root) == 0) {
            std::cout << "工作目录已设置为: " << project_root << std::endl;
        } 
        else {
            std::cerr << "错误：无法设置工作目录到 " << project_root 
            << " (" << strerror(errno) << ")" << std::endl;
        }
    }
HttpServer::~HttpServer(){
    stop();
    if(thread_pool){
        delete thread_pool;
        thread_pool=nullptr;
    }
    instance=nullptr;
}
bool HttpServer::start(){
    server_fd=socket(AF_INET,SOCK_STREAM,0);//创建服务器
    if(server_fd<0){
        cout<<"服务器创建失败"<<endl;
        return 0;
    }
    cout<<"创建服务器成功"<<endl;
    int opt=1;
    setsockopt(server_fd,SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt));
    struct sockaddr_in server_ip;
    server_ip.sin_family=AF_INET;
    server_ip.sin_addr.s_addr=INADDR_ANY;
    server_ip.sin_port=htons(8095);
    if(bind(server_fd,(struct sockaddr*)&server_ip,sizeof(server_ip))<0){//绑定ip端口
        cout<<"绑定ip端口失败"<<endl;
        close(server_fd);
        return 0;
    }
    cout<<"已经绑定端口：8095"<<endl;
    if(listen(server_fd,5)<0){//创建监听
        cout<<"监听失败"<<endl;
        close(server_fd);
        return 0;
    }
    cout<<"监听开始"<<endl;
    cout<<"访问http://localhost:8095"<<endl;
    running=true;//设置循环条件
    return true;
}
void HttpServer::stop(){
    running=false;
    if(server_fd!=-1){
        close(server_fd);
        cout<<"服务器已关闭"<<endl;
        server_fd=-1;
    }
}
void HttpServer::run(){
    thread_pool=new ThreadPool(2);
    int client_num=0;//接入客户端的数量
    signal(SIGINT,HttpServer::signalHandler);//将ctrlc信号和信号接收函数绑定
    while(running){
        cout<<"等待客户端接入"<<endl;
        struct sockaddr_in client_ip;
        socklen_t len_client=sizeof(client_ip);
        int client_fd=accept(server_fd,(struct sockaddr*)&client_ip,&len_client);//客户端接入
        if(client_fd<0){
            cout<<"客户端接入失败"<<endl;
            continue;
        }
        client_num++;
        cout<<client_num<<" 客户端接入"<<endl;
        cout<<"--------------------------------------------"<<endl;
        char client_ipaddr[INET_ADDRSTRLEN];
        inet_ntop(AF_INET,&client_ip.sin_addr,client_ipaddr,sizeof(client_ipaddr));//二进制地址转化为常规地址
        cout<<"客户端地址："<<client_ipaddr<<" 客户端端口号："<<ntohs(client_ip.sin_port)<<endl;
        thread_pool->enqueue([this,client_fd]{
            HttpServer::handleClient(client_fd);//调用客户端操作函数
            close(client_fd);
            cout<<"线程池：客户端已经关闭"<<endl;
            cout<<"--------------------------------------------"<<endl;
        });
        cout << "主线程：已将任务提交到线程池" << endl;
        cout << "--------------------------------------------" << endl;
    }
    delete thread_pool;
    thread_pool=nullptr;
}
void HttpServer::handleClient(int client_fd){
    char client_http_message[4096]={0};
    int http_message_len=recv(client_fd,client_http_message,sizeof(client_http_message)-1,0);//接收http请求
    if(http_message_len==0) cout<<"客户端已断开"<<endl;
    else if(http_message_len<0) cout<<"接收客户端信息失败"<<endl;
    else{
        cout<<"已经接收到客户端请求"<<endl;
        cout<<"请求信息长度为: "<<http_message_len<<endl;
        client_http_message[http_message_len]='\0';
        cout<<"接收开始："<<endl;
        cout<<"--------------------------------------------"<<endl;
        cout<<client_http_message<<endl;
        cout<<"--------------------------------------------"<<endl;
        cout<<"接收接收："<<endl;
        HttpRequest request_data=HttpParser::parse(client_http_message);//调用http解析函数
        cout<<"接收到的信息："<<endl;
        cout<<"--------------------------------------------"<<endl;
        request_data.print();//打印http结构体信息
        cout<<"--------------------------------------------"<<endl;
        string send_message=Response_Builder::bulid(request_data);
        send(client_fd,send_message.c_str(),send_message.length(),0);//发送http响应
        cout<<"已经发送http响应"<<endl;
    }
}
void HttpServer::signalHandler(int signum){
    if(signum==SIGINT){
        cout<<"接收到中断信号，客户端接入后将关闭客户端接口"<<endl;
        if(instance){
            instance->running=false;
        }
    }
}