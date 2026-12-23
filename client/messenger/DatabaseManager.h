#pragma once
#include <expected>
#include <vector>
#include "SQLiteCpp/Database.h"

enum class DataError {
    None,
    WrongData,
    WrongType,
    FailedConnection,
    FailedToSend,
    FailedToExecute,
    FailedToFetch
};

class DatabaseManager {
private:
    const std::string m_dbPath = "../server/storage/localstorage/messenger.db";
    SQLite::Database db;

public:
    explicit DatabaseManager();
    std::expected<void, DataError> initializeSchema();
    [[nodiscard]] std::expected<void, DataError> sendMessage(const std::string &nickname,
                                                             const std::string &message) const;
    [[nodiscard]] std::expected<void, DataError> cleanMessages() const;
    [[nodiscard]] std::expected<std::vector<std::string>, DataError> fetchHistory() const;
};
