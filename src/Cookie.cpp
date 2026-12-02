#include "Cookie.h"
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
    
    char hex[32];
    sodium_bin2hex(hex, 32, buf, 32);

    return std::string(hex);
}

Cookie::Cookie()
    :cookieName("session")
    ,cookieContent(genSessionID())
{ }

std::string Cookie::toString() const{
    std::string cookieStr;

    cookieStr += cookieName + "=" + cookieContent + ";";
    cookieStr += "SameSite=" + SameSiteEnumToStr(sameSite);
    
    if(secure){
        cookieStr += ";Secure";
    }
    if(httpOnly){
        cookieStr += ";httpOnly";
    }
    return cookieStr; 
}

std::string Cookie::getCookieContent() const{
    return cookieContent;
}

