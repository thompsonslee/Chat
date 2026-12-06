#include "User.h"


User::User(const std::string &username, const std::string &password)
    :username(username)
{
    this->salt = Hasher::genSalt();
    this->hash = Hasher::hash(password, this->salt);
}

User::User(std::string &username, std::string &password, Salt &salt)
    :username(username)
    ,salt(salt)

{
    this->hash = Hasher::hash(password, salt);
}

User::User(int id, std::string &username, Hash &hash, Salt &salt)
    :id(id)
    ,username(username)
    ,hash(hash)
    ,salt(salt)
{ }


User &User::operator=(const User &user){
    this->id = user.id;
    this->username = user.username;
    this->hash = user.hash;
    this->salt = user.salt;
    
    return *this;
}
