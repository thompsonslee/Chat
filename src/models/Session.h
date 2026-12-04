#pragma once

class Session{
    public:
        Session(int sessionID, int userID);
        ~Session();
        int getSessionID() const {return this->sessionID;};
        int getUserID() const {return this->userID;};
    private:
        int sessionID;
        int userID;
};
