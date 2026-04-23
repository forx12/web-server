#include<iostream>
#include "server.h"
int main(){
    try{
        HttpServer server(8095,"./www");//创建服务器实例
        if(!server.start()){//启动服务器
            cout<<"服务器启动失败"<<endl;
            return 0;
        }
        server.run();//调用循环接入客户端的函数
    }
    catch(const exception& e){
        cout<<"程序运行发生异常: "<<e.what()<<endl;
        return 0;
    }
    return 0;
}