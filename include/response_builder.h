#ifndef RESPONSE_BUILDER_H
#define RESPONSE_BUILDER_H
#include "http_parser.h"
#include<string>
using namespace std;
class Response_Builder{
public:
    static string bulid(const HttpRequest& request);
};
#endif