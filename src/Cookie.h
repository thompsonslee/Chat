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
    ~Cookie();
    std::string toString() const;
    std::string getCookieContent() const;
private:
    std::string cookieName;
    std::string cookieContent;
    bool secure = true;
    bool httpOnly = true;
    SameSite sameSite = SameSite::Lax;
    std::string genCookieName();
};
