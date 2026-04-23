#include "file_handler.h"
#include<iostream>
#include<unordered_map>
#include<sys/stat.h>
#include<fstream>
bool FileHandler::exists(const string& path_file){//查看文件是否存在
    struct stat buffer;
    return (stat(path_file.c_str(),&buffer)==0);
}
size_t FileHandler::size(const string& path_file){//获取文件大小
    struct stat buffer;
    if(stat(path_file.c_str(),&buffer)==0) return buffer.st_size;
    return -1;
}
string FileHandler::read(const string& path_file){//读取文件内容
    ifstream content_point(path_file,ios::binary|ios::ate);
    if(!content_point) return "";
    streamsize len=content_point.tellg();
    string content_file(len,'\0');
    content_point.seekg(0,ios::beg);
    if(!content_point.read(&content_file[0],len)) return "";
    return content_file;
}
string FileHandler::getMimeType(const string& path_file){//获取mime类型
    size_t pos=path_file.find_last_of('.');
    if(pos==string::npos) return "application/octet-stream";
    string ex_name=path_file.substr(pos+1);
    unordered_map<string,string> total_mime={//常见mime类型
        {"html","text/html; charset=utf-8"},
        {"htm","text/html; charset=utf-8"},
        {"txt","text/plain; charset=utf-8"},
        {"json","application/json; charset=utf-8"},
        {"js","application/javascript; charset=utf-8"},
        {"xml","application/xml; charset=utf-8"},
        {"css","text/css; charset=utf-8"},
        {"jpg","image/jpeg"},
        {"jpeg","image/jpeg"},
        {"png","image/png"},
        {"gif","image/gif"},
        {"ico","image/ico"},
        {"svg","image/svg+xml"},
        {"mp3","audio/mpeg"},
        {"mp4","video/mp4"},
        {"zip","application/zip"},
        {"pdf","application/pdf"}
    };
    auto pair_data=total_mime.find(ex_name);
    if(pair_data==total_mime.end()) return "application/octet-stream";
    return pair_data->second;
}