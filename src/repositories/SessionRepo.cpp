#include"SessionRepo.h"
#include <optional>

std::optional<Session> SessionRepo::getSession(int userID){

    std::string sql = R"(
SELECT *
FROM sessions
WHERE userID = ?
    )";

    DatabaseQuery dbQuery(this->db->getDbConnection(), sql);

    dbQuery.bind(1, userID);
    dbQuery.step();

    if(dbQuery.getResultsCount() == 0){
        return std::nullopt;
    }

    Session session(dbQuery.getText(1), userID);

    return session;
}

void SessionRepo::createSession(const Session &session){
    
    std::string sql = R"(
INSERT INTO sessions
(sessionID, userID)
VALUES (?,?)
    )";

    DatabaseQuery dbQuery(this->db->getDbConnection(), sql);
    dbQuery.bind(1, session.getSessionID());
    dbQuery.bind(2, session.getUserID());
    dbQuery.step();

};

void SessionRepo::removeSession(int userId){
    std::string sql = R"(
DELETE FROM sessions
WHERE userID = ?
    )";

    DatabaseQuery dbQuery(this->db->getDbConnection(), sql);
    dbQuery.bind(1, userId);
    dbQuery.step();
}
