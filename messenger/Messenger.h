#pragma once
#include <expected>
#include <iostream>

#include "DatabaseManager.h"

enum class MessageErrors {
    None,
    QueryFailed,
    HistoryUnavailable,
    InputFailed,
    FailedToSend
};

class Messenger {
private:
    std::string m_nickname;
    std::string m_message;
    DatabaseManager db;

public:
    explicit Messenger();

    std::expected<void, MessageErrors> openSession();
    std::expected<void, MessageErrors> closeSession();
    std::expected<void, MessageErrors> cleanMessages();
    std::expected<void, MessageErrors> sendMessage();
    std::expected<void, MessageErrors> showHistory();
    static std::expected<void, MessageErrors> displayMenu();
};
