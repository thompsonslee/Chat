#include "Cookie.h"
#include <sstream>
#include <stdexcept>
#include <string>

std::string SameSiteEnumToStr(SameSite sameSite){
    switch (sameSite) {
        case SameSite::Strict:  return "Strict";
        case SameSite::Lax:     return "Lax";
        case SameSite::None:    return "None";
    }
}

std::string genSessionID(){

    unsigned char buf[32];
    randombytes_buf(buf, 32);
    
    char hex[65];
    sodium_bin2hex(hex, 65, buf, 32);

    return std::string(hex);
}

Cookie::Cookie()
    :paramName("session")
    ,paramContent(genSessionID())
{ }

//this was a stupid idea 

//Cookie::Cookie(std::string &str){
//    
//    int equalsIndex = str.find("=");
//
//    if(equalsIndex == std::string::npos){
//        throw new std::runtime_error("attempt to parse set-cookie string failed");
//    }
//
//    paramName = str.substr(0, equalsIndex);
//
//    paramContent = 
//            str.substr(equalsIndex +1,
//            str.find(';') - equalsIndex
//            );
//};

std::string Cookie::toString() const{
    std::string cookieStr;

    cookieStr += paramName + "=" + paramContent + ";";
    cookieStr += "SameSite=" + SameSiteEnumToStr(sameSite);
    
    if(secure){
        cookieStr += ";Secure";
    }
    if(httpOnly){
        cookieStr += ";httpOnly";
    }
    return cookieStr; 
}

std::string Cookie::getParamContent() const{
    return paramContent;
}

std::ostream &operator<<(std::ostream &os, const Cookie &cookie){
    os << cookie.toString();
    return os;
};
