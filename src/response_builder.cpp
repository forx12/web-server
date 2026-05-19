#include "response_builder.h"
#include "file_handler.h"
#include<iostream>
#include<sstream>
static string buildErrorResponse(int status_code,const string& title,const string& message){//生成错误响应信息
    ostringstream errorstream;
    string error=
    "<!DOCTYPE html>\n"
    "<html>\n"
    "<head>\n"
    "<title>"+title+"</title>\n"
    "</head>\n"
    "<body>\n"
    "<h1>"+to_string(status_code)+" "+title+"</h1>\n"
    "<h2>"+message+"</h2>\n"
    "<p><a href=\"/\">返回首页</a></p>\n"
    "</body>\n"
    "</html>";
    errorstream<<"HTTP/1.1 "<<status_code<<" "<<title<<"\r\n";
    errorstream<<"Content-Type: text/html; charset=utf-8\r\n";
    errorstream<<"Content-Length: "<<error.length()<<"\r\n";
    errorstream<<"Connection: close\r\n"<<"\r\n";
    errorstream<<error;
    return errorstream.str();
}
static string buildSuccessResponse(const string& content,const string& mime_type){//生成正确响应信息
    ostringstream SuccessResponse;
    SuccessResponse<<"HTTP/1.1 200 OK\r\n";
    SuccessResponse<<"Content-Type: "<<mime_type<<"\r\n";
    SuccessResponse<<"Content-Length: "<<content.length()<<"\r\n";
    SuccessResponse<<"Connection: close\r\n"<<"\r\n"<<content;
    return SuccessResponse.str();
}
string Response_Builder::bulid(const HttpRequest& request){
    if(!HttpParser::isavl(request)){
        return buildErrorResponse(400,"Bad Request","请求格式错误");
    }
    if(request.method!="GET"){
        return buildErrorResponse(501,"Not Implemented","不支持非GET类方法");
    }
    string path_total=request.path;
    if(path_total=="/") path_total="/index.html";
    if(path_total.find("..")!=string::npos){
        return buildErrorResponse(403,"Forbidden","不允许遍历访问");
    }
    path_total="./www"+path_total;
    cout<<"当前访问的路径："<<path_total<<endl;
    if(!FileHandler::exists(path_total)){
        return buildErrorResponse(404,"Not Found","文件路径不存在");
    }
    string content=FileHandler::read(path_total);
    if(content.empty()){
        cout<<"文件路径："<<path_total<<endl;
        return buildErrorResponse(500,"Internal Server Error","文件内容为空");
    }
    string mime=FileHandler::getMimeType(path_total);
    return buildSuccessResponse(content,mime);
}