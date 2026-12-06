#pragma once

#include <string>
class Session{
    public:
    Session(std::string sessionID, int userID)
        :sessionID(sessionID)
        ,userID(userID)
    { }
        ~Session() = default;
        std::string getSessionID() const {return this->sessionID;};
        int getUserID() const {return this->userID;};
    private:
        std::string sessionID;
        int userID;
};
