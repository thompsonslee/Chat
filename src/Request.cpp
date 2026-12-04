#include "HttpMessage.h"
#include <iostream>
#include <optional>
#include <ostream>
#include <sstream>
#include <string>

Request::Request(std::string &http){

    std::istringstream stream(http);
    std::string methodstr;
    stream >> methodstr;


    std::optional<Method> methodConvert = convertToMethod(methodstr);
    if(!methodConvert.has_value()){
        throw std::runtime_error("failed to get method from html");
    }

    method = methodConvert.value();
    std::string token;
    std::string pathstr;
    stream >> pathstr;

    this->path = pathstr;
    
    //dont do anything with version at the moment
    std::string version;
    while(stream >> token){
        if(token == "Cookie"){
            if(this->cookie.has_value()){
                throw std::runtime_error("cookie for request has already been set. currently no support for multiple cookies )");
            }

            std::string cookiestr;
            std::getline(stream, cookiestr);
            this->cookie = Cookie(cookiestr);
            
            //go back one
            stream.seekg(-1, std::ios::cur);
            continue;
        }
        
        //handle other stuff

    }

    
}

std::optional<Cookie> Request::getCookie(){
    return cookie;
}

std::string Request::getBody() const {
    return this->body;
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
