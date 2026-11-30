#pragma once
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <unordered_map>
#include "HttpMessage.h"

using handler = std::function<void(const Request&, Response&)>;

class Server{
    public: 
        Server();
        void start();
        void get(std::string path, handler getHandler);
        void post(std::string path, handler postHandler);
    private:
        std::unordered_map<std::string, handler> getHandlers;
        std::unordered_map<std::string, handler> postHandlers;
        void setupPaths();
};
