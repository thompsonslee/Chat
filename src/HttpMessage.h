#pragma once
#include <sys/socket.h>
#include <optional>
#include <string>
#include <unordered_map>
#include <iostream>
#include <vector>
#include "Cookie.h"

enum class Method{
    GET,
    POST,
    PUT,
    PATCH,
    DELETE,
    HEAD,
    OPTIONS,
    CONNECT,
    TRACE,
    QUERY
};

inline std::optional<Method> convertToMethod(const std::string &str){
    std::unordered_map<std::string, Method> map{
        {"GET", Method::GET},
        {"POST", Method::POST},
        {"PUT", Method::PUT},
        {"PATCH", Method::PATCH},
        {"DELETE", Method::DELETE},
        {"HEAD", Method::HEAD},
        {"OPTIONS", Method::OPTIONS},
        {"CONNECT", Method::CONNECT},
        {"TRACE", Method::TRACE},
        {"QUERY", Method::QUERY},
    };

    auto method = map.find(str);
    if(method == map.end()){
        return std::nullopt;
    }
    return method->second;
}

inline std::ostream &operator<<(std::ostream &os, Method m){
    switch(m){
        case Method::GET:     return os << "GET";
        case Method::POST:    return os << "POST";
        case Method::PUT:     return os << "PUT";
        case Method::PATCH:   return os << "PATCH";
        case Method::DELETE:  return os << "DELETE";
        case Method::HEAD:    return os << "HEAD";
        case Method::OPTIONS: return os << "OPTIONS";
        case Method::CONNECT: return os << "CONNECT";
        case Method::TRACE:   return os << "TRACE";
        case Method::QUERY:   return os << "QUERY";
    }
    return os << "UNKNOWN";
}

class HttpMessage{
    public:
        virtual ~HttpMessage() = default;
    protected:
        HttpMessage() = default;
        std::string content_type;
        std::string host;
        int content_length = 0;
        std::string body;
};

class Request : public HttpMessage{
    public:
        Request(std::string &http);
        Method getMethod();
        std::string getPath();
        std::string getBody() const;
        std::optional<std::string> getCookieField(){return this->cookieField;};
        friend std::ostream &operator<<(std::ostream &, const Request &);

    private:
        Method method;
        std::string path;
        std::string cookieField;

};

class Response : public HttpMessage{
    public:
        Response(int client);
        void send();
        void setContent_type(std::string content_type);
        void setHost(std::string &host);
        void setContent_length(int content_length);
        void setStatus_code(int status_code);
        void setBody(std::string body);
        std::string responseToString() const;
        void addCookie(Cookie &cookie);
        friend std::ostream &operator<<(std::ostream &, const Response&);

    private:
        int client = -1;
        int status_code = 200;
        std::vector<Cookie> cookies;
    
};


