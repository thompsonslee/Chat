#include"SessionRepo.h"
#include <optional>



std::optional<Session> SessionRepo::getSession(int userID){

    std::string sql = R"(
SELECT *
FROM sessions
WHERE userID = ?
    )";

    DatabaseQuery dbQuery(this->db->getDbConnection(), sql);

    dbQuery.bind(0, userID);
    dbQuery.step();

    if(dbQuery.getResultsCount() == 0){
        return std::nullopt;
    }

    Session session(dbQuery.getNum(1), userID);

    return session;
}

void SessionRepo::createSession(const Session &session){
    
    std::string sql = R"(
INSERT INTO sessions
(sessionID, userID)
VALUES (?,?)
    )";

    DatabaseQuery dbQuery(this->db->getDbConnection(), sql);
    dbQuery.bind(0, session.getSessionID());
    dbQuery.bind(1, session.getUserID());
    dbQuery.step();

};
