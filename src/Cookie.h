#pragma once
#include <string>
#include <sodium.h>


enum class SameSite{
    Strict,
    Lax,
    None
};


class Cookie{
public:
    Cookie();
    ///constructs cookie based on text after "Cookie:" field in http
    Cookie(std::string &str);
    ~Cookie();
    std::string toString() const;
    std::string getCookieContent() const;
    friend std::ostream &operator<<(std::ostream &os, const Cookie &cookie);

private:
    std::string cookieName;
    std::string cookieContent;
    bool secure = true;
    bool httpOnly = true;
    SameSite sameSite = SameSite::Lax;
    std::string genCookieName();
};
