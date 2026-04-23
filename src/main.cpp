#include<iostream>
#include "server.h"
int main(){
    try{
        HttpServer server(8095,"./www");
        if(!server.start()){
            cout<<"服务器启动失败"<<endl;
            return 0;
        }
        server.run();
    }
    catch(const exception& e){
        cout<<"程序运行发生异常: "<<e.what()<<endl;
        return 1;
    }
    return 0;
}