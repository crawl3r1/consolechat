#pragma once
#include <expected>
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
    std::mutex m_mutex;
    int m_height = 25;
    int m_row = 0;

private:
    void drawPrompt();

public:
    explicit Messenger();
    ~Messenger();
    std::optional<std::string> readLine();
    void print(const std::string &message);
    std::expected<void, MessageErrors> openSession(Network &network);
    std::expected<void, MessageErrors> displayMenu();
};
