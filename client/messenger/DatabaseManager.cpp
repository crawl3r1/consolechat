#include "DatabaseManager.h"
#include <iostream>
#include "../../server/storage/generated/consolechat_sql.h"

DatabaseManager::DatabaseManager() : db(m_dbPath, SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE) {
    initializeSchema().value();
}

std::expected<void, DataError> DatabaseManager::initializeSchema() {
    try {
        db.exec(sql::schema);
        return {};
    } catch (const SQLite::Exception &) {
        return std::unexpected(DataError::FailedToExecute);
    }
}

std::expected<void, DataError> DatabaseManager::cleanMessages() const {
    try {
        SQLite::Statement clean(db, sql::clean_messages);
        clean.exec();
        std::cout << "Cleaned up history.\n";
        return {};
    } catch (const SQLite::Exception &) {
        return std::unexpected(DataError::FailedToExecute);
    }
}

std::expected<void, DataError> DatabaseManager::sendMessage(const std::string &nickname,
                                                            const std::string &message) const {
    try {
        SQLite::Statement insert(db, sql::insert_message);
        insert.bind(1, nickname);
        insert.bind(2, message);
        insert.exec();
    } catch (SQLite::Exception &) {
        return std::unexpected(DataError::FailedToExecute);
    }

    return {};
}

std::expected<std::vector<std::string>, DataError> DatabaseManager::fetchHistory() const {
    try {
        SQLite::Statement history(db, sql::select_history);
        history.bind(1, 10);
        std::vector<std::string> lines;
        while (history.executeStep()) {
            lines.push_back(history.getColumn(0).getString() + ": " +
                            history.getColumn(1).getString());
        }
        return lines;
    } catch (SQLite::Exception &e) {
        return std::unexpected(DataError::FailedToExecute);
    }
}
