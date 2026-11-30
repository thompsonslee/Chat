#include "HttpMessage.h"
#include <iostream>
#include <ostream>

Request::Request(std::string &http){
    std::optional<Method> methodConvert = convertToMethod(http.substr(0, http.find(' ')));
    if(!methodConvert.has_value()){
        throw std::runtime_error("failed to get method from html");
    }

    method = methodConvert.value();

    int pathStart = http.find('/');
    int pathEnd = http.find(' ', pathStart);

    if(pathStart == std::string::npos){
        throw std::runtime_error("invalid html received when constructing HttpMessage");
    }
    
    path = http.substr(pathStart, pathEnd- pathStart);
}


Method Request::getMethod(){
    return method;
};

std::string Request::getPath(){
    return path;
};


std::ostream &operator<<(std::ostream &os, const Request &req){
    os << req.method << " " << req.path << " HTTP/1.1\r\n";
    os << "Host: " << req.host << "\r\n";
    os << "Content-Type: " << req.content_type << "\r\n";
    os << "Content-Length: " << req.content_length << "\r\n\r\n";
    os << req.body;

    return os;
};
