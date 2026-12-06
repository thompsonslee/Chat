#pragma once
#include "../models/Session.h"
#include "../Database.h"

class SessionRepo{
public:
    SessionRepo(Database *db) : db(db){}
    std::optional<Session> getSession(int userId);
    void createSession(const Session &session);
    void removeSession(int userId);
private:
    Database *db;
    int userId;
    std::string sessionId;
};
