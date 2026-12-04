#include "Storage.h"

Storage::Storage()
    :database(Database{})
    ,userRepo(UserRepo(&database))
    ,sessionRepo(SessionRepo(&database))
{ }
