#include "HttpMessage.h"
#include <string>
#include <unistd.h>

Response::Response(int client):client(client){ }

void Response::setContent_type(std::string content_type){
    this->content_type = content_type;
}
void Response::setHost(std::string &host){
    this->host = host;
}
void Response::setContent_length(int content_length){
    this->content_length = content_length;
}
void Response::setStatus_code(int status_code){
    this->status_code = status_code;
}

void Response::setBody(std::string body){
    this->body = body;
    this->content_length = body.size();
}

std::string Response::responseToString() const{
    std::string response;
    response += "HTTP/1.1 " + std::to_string(this->status_code);
    response += " OK\r\n";
    response += "content_length: " + std::to_string(body.size()) + "\r\n\r\n";
    response += body;
    return response;

}

void Response::send(){
    std::cout << "sending response: " << std::endl;
    std::cout << responseToString() << std::endl;

    std::string response = responseToString();
    write(client, response.data(), response.size());
}



std::ostream &operator<<(std::ostream &os, const Response &res){
    os << res.responseToString();
    return os;
};
