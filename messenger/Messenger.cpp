#include "Messenger.h"

Messenger::Messenger() {
    openSession().value();
}

std::expected<void, MessageErrors> Messenger::openSession() {
    std::cout << "Enter nickname:";
    std::getline(std::cin, m_nickname);
    if (!std::cin) {
        return std::unexpected(MessageErrors::QueryFailed);
    }
    std::cout << "Opened a local session. \n";
    std::cout << "Use '/' prefix to use commands \n";
    std::cout << "Available commands: \n";
    std::cout << "  /clean - cleanup messages in database \n";
    std::cout << "  /exit  - exit current session and close client \n";
    std::cout << "  /help  - display this menu \n";

    return {};
}

std::expected<void, MessageErrors> Messenger::closeSession() {
}

std::expected<void, MessageErrors> Messenger::cleanMessages() {
}

std::expected<void, MessageErrors> Messenger::sendMessage() {
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, m_message);
        auto ok = db.sendMessage(m_nickname, m_message);
        if (m_message == "/exit") {
            break;
        }
        if (m_message == " " || m_message.empty()) {
            continue;
        }
        if (!ok) {
            std::cout << "Failed to send message!";
            return std::unexpected(MessageErrors::FailedToSend);
        }
        if (std::cin) {
            m_message.clear();
        }
    }

    return {};
}

std::expected<void, MessageErrors> Messenger::showHistory() {
}

std::expected<void, MessageErrors> Messenger::displayMenu() {
    std::cout << "Use '/' prefix to use commands \n";
    std::cout << "Available commands: \n";
    std::cout << "  /clean - cleanup messages in database \n";
    std::cout << "  /exit  - exit current session and close client \n";
    std::cout << "  /help  - display this menu \n";

    return {};
}
