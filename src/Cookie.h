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

    ///constructs cookie with parameter "session" and generates a session ID
    Cookie();
    ///constructs cookie based on text after "Cookie:" field in http
    //Cookie(std::string &str);
    ~Cookie() = default;
    std::string toString() const;
    std::string getParamContent() const;
    friend std::ostream &operator<<(std::ostream &os, const Cookie &cookie);

private:
    std::string paramName;
    std::string paramContent;
    bool secure = true;
    bool httpOnly = true;
    SameSite sameSite = SameSite::Lax;

    std::string genCookieName();
};
