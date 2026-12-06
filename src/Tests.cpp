#include "Tests.h"
#include "models/Session.h"
#include "models/User.h"
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>


Test::Test():storage(Storage()){
    
}

void Test::runAllTests(){
    testCookies();
}

void Test::testCookies(){
    storage.database.clearDB();

    std::cout << "running Cookies test" << std::endl;
    
    std::string username1 = "testUser1";
    std::string password1 = "aSecurePassword";
    User user(username1, password1);

    //store and retrieve to generate id for user
    storage.userRepo.createUser(user);
    std::optional<User> userGet = storage.userRepo.getUser(username1, password1);
    if(userGet == std::nullopt){
        throw std::runtime_error("failed to retrieve user from database");
    }

    user = userGet.value();
    
    //cookie gens us a session ID
    Cookie cookie1{};
    

    std::string sessionID = cookie1.getParamContent();
    Session session(sessionID, user.getID());
    storage.sessionRepo.createSession(session);
    
    //we would send a response to the client with the cookie made
    
    //when receiving cookie from client later
    std::string cookiestr = "session=";
    cookiestr += sessionID;

    std::optional<Session> retrievedSession = storage.sessionRepo.getSession(user.getID());

    if(!retrievedSession.has_value()){
        throw std::runtime_error("failed to retrieve session for user");
    }

    std::optional<User> retrievedUser = storage.userRepo.getUser(retrievedSession->getUserID());

    if(!retrievedUser.has_value()){
        std::string err = "failed to retrieve user from database\n";
        err += "id used to attempt to find the user: " + std::to_string(retrievedSession.value().getUserID()) += "\n";
        err += "assumed actual user id: " + std::to_string(user.getID());
        throw std::runtime_error(err);
    }

    std::cout << "CookiesTest completed" << std::endl;
}
