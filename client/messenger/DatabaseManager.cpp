#include "DatabaseManager.h"
#include <iostream>
#include "../server/generated/consolechat_sql.h"

DatabaseManager::DatabaseManager() : db(m_dbPath, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE) {
    initializeSchema().value();
}

std::expected<void, DataError> DatabaseManager::initializeSchema() {
    if (db.exec(sql::schema)) {
        return std::unexpected(DataError::FailedToExecute);
    }

    return {};
}

std::expected<void, DataError> DatabaseManager::sendMessage(const std::string &nickname,
                                                            const std::string &message) const {
    SQLite::Statement insert(db, sql::insert_message);
    insert.bind(1, nickname);
    insert.bind(2, message);
    if (!insert.exec()) {
        return std::unexpected(DataError::FailedToExecute);
    }

    return {};
}

std::expected<void, DataError> DatabaseManager::cleanMessages() const {
    SQLite::Statement clean(db, sql::clean_messages);
    std::cout << "Cleaned up history.\n";
    if (!clean.exec()) {
        return std::unexpected(DataError::FailedToExecute);
    }
    return {};
}

void DatabaseManager::fetchHistory() const {
    SQLite::Statement history(db, sql::select_history);
    history.bind(1, 10);
    while (history.executeStep()) {
        std::cout << history.getColumn(0).getString() << ": "
                << history.getColumn(1).getString() << "\n";
    }
}
