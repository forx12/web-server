#include "http_parser.h"
#include<iostream>
#include<sstream>
void HttpRequest::print() const{//打印http请求信息结构体
    cout<<"http请求解析："<<endl;
    cout<<"--------------------------------------"<<endl;
    cout<<"方法："<<method<<endl;
    cout<<"路径："<<path<<endl;
    cout<<"版本："<<version<<endl;
    cout<<"请求头信息："<<endl;
    for(auto &line:headers){
        cout<<line.first<<"："<<line.second<<endl;
    }
    cout<<"--------------------------------------"<<endl;
}
HttpRequest HttpParser::parse(const char* request_string){//http请求解析
    istringstream request_data(request_string);
    string line;
    HttpRequest request_result;
    if(getline(request_data,line)){//解析请求行
        istringstream line_data(line);
        line_data>>request_result.method>>request_result.path>>request_result.version;
        if(!request_result.version.empty()&&request_result.version.back()=='\r') request_result.version.pop_back();
    }
    while(getline(request_data,line)){//解析请求头
        size_t pos=line.find(':');
        if(pos==string::npos) continue;
        string key=line.substr(0,pos),value=line.substr(pos+1);
        //去除多余空格和换行符
        pos=key.find_first_not_of(" \r\n\t");
        if(pos!=string::npos) key.erase(0,pos);
        pos=key.find_last_not_of(" \r\n\t");
        if(pos!=key.size()-1) key.erase(pos+1);
        pos=value.find_first_not_of(" \r\n\t");
        if(pos!=string::npos) value.erase(0,pos);
        pos=value.find_last_not_of(" \r\n\t");
        if(pos!=value.size()-1) value.erase(pos+1);
        request_result.headers[key]=value;
    }
    return request_result;
}
bool HttpParser::isavl(const HttpRequest& req){//判断请求行是否合理
    if(req.method.empty()||req.path.empty()||req.version.empty()) return false;
    else if(!req.path.empty()&&req.path[0]!='/') return false;
    else if(!req.version.empty()&&req.version.find("HTTP/")!=0) return false;
    return true;
}