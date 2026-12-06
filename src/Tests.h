#pragma once
#include "./Cookie.h"
#include "./Storage.h"


class Test{

public:
    Test();
    void testCookies();
    void runAllTests();
private:
    Storage storage;
};
