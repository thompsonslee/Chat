#pragma once
#include <string>
#include "Hasher.h"

class User{
    private:
        int id;
        std::string username;
        Hash hash;
        Salt salt;

    public:
        User();
        User(const std::string &username, const std::string &password);
        User(std::string &username, std::string &password, Salt &salt);
        User(int id, std::string &username, Hash &hash, Salt &salt);
        int getID(){return this->id;};
        std::string getUserName(){return this->username;};
        Hash getHash(){return this->hash;};
        Salt getSalt(){return this->salt;};
        User &operator=(const User &user);
};
