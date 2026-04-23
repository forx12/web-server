#ifndef RESPONSE_BUILDER_H
#define RESPONSE_BUILDER_H//发送http响应
#include "http_parser.h"
#include<string>
using namespace std;
class Response_Builder{
public:
    static string bulid(const HttpRequest& request);//响应函数
};
#endif