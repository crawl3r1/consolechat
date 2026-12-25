#pragma once
#include <expected>
#include <functional>
#include <iostream>
#include <unordered_map>

#include "DatabaseManager.h"
#include "../network/network.h"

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
    explicit Messenger(Network &network);

    std::optional<std::string> readLine();
    void print(const std::string &message);

    std::expected<void, MessageErrors> openSession(Network &network);
    void cleanMessages() const;
    std::expected<std::string, MessageErrors> sendMessage();
    void handleCommand();
    std::expected<void, MessageErrors> showHistory();
    static std::expected<void, MessageErrors> displayMenu();
};
