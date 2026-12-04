#include "server.h"
#include "HttpMessage.h"
#include "Storage.h"
#include "./models/Session.h"
#include <optional>
#include <stdexcept>

using nlohmann::json;

std::string readFile(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if(!f.is_open()){
        std::string err = "could not open file at path: ";
        err += path;
        throw std::runtime_error(err);
    }
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

void Server::setupPaths(){
    this->get("/", [](const Request &req, Response &res){
        res.setContent_type("text/html; charset=UTF-8");

        res.setBody(readFile("./src/front/html/index.html"));

        res.send();
    });

    this->get("/style.css", [](const Request &req, Response &res){
        res.setContent_type("text/css; charset=UTF-8");
        res.setBody(readFile("./src/front/style.css"));

        res.send();
    });

    this->get("/app.js", [](const Request &req, Response &res){
        res.setContent_type("text/javascript; charset=UTF-8");
        res.setBody(readFile("./src/front/dist/app.js"));

        res.send();
    });

    this->get("/login.html", [](const Request &req, Response &res){
        res.setContent_type("text/html; charset=UTF-8");
        res.setBody(readFile("./src/front/html/login.html"));

        res.send();
    });

    this->get("/login", [storage = this->storage](const Request &req, Response &res){

        //find session if there
        json body = json::parse(req.getBody());

        if(body.is_null()){
            res.setStatus_code(400);
            res.send();
            return;
        }
        
        int userId= body["ID"];

        std::optional<Session> session = storage->sessionRepo.getSession(userId);

        if(session == std::nullopt){
            res.setStatus_code(404);
            res.send();
            return;
        }






    });
}

Server::Server(Storage *storage) : storage(storage){
    setupPaths();
}

void Server::get(std::string path, handler getHandler){
    getHandlers.try_emplace(path, getHandler);
};

void Server::post(std::string path, handler getHandler){
    postHandlers.try_emplace(path, getHandler);
};

void Server::start(){

    int server = socket(AF_INET, SOCK_STREAM, 0);
    
    int yes = 1;

    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    sockaddr_in addr{};

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons(8080);

    if(bind(server, (sockaddr*)&addr, sizeof(addr)) > 0){
        std::cout << "failed to bind server" << std::endl;
    }

    listen(server, 16);

    std::cout << "listening on http://localhost:8080\n";

    while(true){
        int client = accept(server, nullptr, nullptr);

        if(client < 0){
            continue;
        }

        char buf[4096];
        ssize_t n = read(client, buf, sizeof(buf) - 1);
        
        if(n > 0){
            buf[n] = '\0';
            std::string req(buf, n);

            Request request(req);
            //int start = req.find('/');
            //int end = req.find(' ', start);
            
            //std::string type = req.substr(' ');
            //std::string requestedData = req.substr(start, end - start);
            
            //std::cout << "request: " << req << std::endl;
            //std::cout << "type: " << requestedData << std::endl;
            
            Response response(client);
            if(request.getMethod() == Method::GET){
                if(getHandlers.find(request.getPath()) == getHandlers.end()){
                    std::cout << "could not find handler for path: " << request.getPath() << std::endl;
                    continue;
                }

            getHandlers.at(request.getPath())(request,response);
                        
            } else if (request.getMethod() == Method::POST){
                postHandlers.find(request.getPath())->second(request,response);
            }
        }

        close(client);
    }
}
