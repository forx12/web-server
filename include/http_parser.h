#ifndef HTTP_PARSE_H
#define HTTP_PARSE_H
#include<string>
#include<unordered_map>
using namespace std;
struct HttpRequest{
    string method;//方法
    string path;//路径
    string version;//版本
    unordered_map<string,string> headers;//请求头
    void print() const;//打印请求（由于调试信息）
};
class HttpParser{
    public:
        static HttpRequest parse(const char* request_string);//http请求解析
        static bool isavl(const HttpRequest& req);//确认解析的http是否合法
};
#endif