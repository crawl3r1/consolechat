#pragma once
#include <map>
#include <memory>
#include <string>

#include "../Session.h"
#include "../user/User.h"

class DatabaseManager;

class ChatService {
public:
    explicit ChatService(DatabaseManager& db) : m_db(db) {}

    void connect(const std::shared_ptr<session>& client);

private:
    void handle(const std::shared_ptr<session>& from, const std::string& line);
    void post(session& from, const User& user, const std::string& text);

    DatabaseManager& m_db;
    std::map<std::shared_ptr<session>, User> m_users;
};