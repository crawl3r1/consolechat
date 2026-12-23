#pragma once
#include <expected>
#include <functional>
#include <iostream>
#include <unordered_map>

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
    void cleanMessages();
    std::expected<std::string, MessageErrors> sendMessage();
    void handleCommand();
    std::expected<void, MessageErrors> showHistory();
    static std::expected<void, MessageErrors> displayMenu();
};
