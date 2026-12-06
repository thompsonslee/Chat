#include "Tests.h"
#include "server.h"
#include "models/Hasher.h"
#include "Database.h"
#include "./repositories/UserRepo.h"
#include "./repositories/SessionRepo.h"
#include "./Storage.h"
#include <stdexcept>

void runTests();

int main(){

    Test test{};
    
    test.runAllTests();

    //Storage storage{};
    //Server server = Server(&storage);
    //server.start();
}

void runTests(){
    try{

        Hasher::test();

        Database db{};

        UserRepo userRepo(&db);
        userRepo.testUserRepo();
    } catch (std::runtime_error *e){
        std::string err (e->what());
        std::cout << err << std::endl;
    }
}
