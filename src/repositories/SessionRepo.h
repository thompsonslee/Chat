#pragma once
#include "../models/Session.h"
#include "../Database.h"

class SessionRepo{
public:
    SessionRepo(Database *db) : db(db){}
    std::optional<Session> getSession(int id);
    void createSession(const Session &session);
private:
    Database *db;
    int userId;
    int sessionId;
};
