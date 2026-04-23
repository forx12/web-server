#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H
#include<string>
using namespace std;
class FileHandler{
public:
    static bool exists(const string& path_file);
    static size_t size(const string& path_file);
    static string read(const string& path_file);
    static string getMimeType(const string& path_file);
};
#endif