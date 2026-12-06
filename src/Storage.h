#pragma once
#include "./Cookie.h"
#include "./Database.h"
#include "./repositories/SessionRepo.h"
#include "./repositories/UserRepo.h"
class Storage{
public:
    Storage();
    ~Storage() = default;
    Database database;
    UserRepo userRepo;
    SessionRepo sessionRepo;
private:
};
