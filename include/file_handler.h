#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H//文件操作
#include<string>
using namespace std;
class FileHandler{
public:
    static bool exists(const string& path_file);//检测文件是否存在
    static size_t size(const string& path_file);//获取文件大小
    static string read(const string& path_file);//获取文件内容
    static string getMimeType(const string& path_file);//获取mime类型
};
#endif