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
    displayMenu().value();

    return {};
}

std::expected<void, MessageErrors> Messenger::closeSession() {
}

void Messenger::cleanMessages() {
    db.cleanMessages().value();
}

std::expected<std::string, MessageErrors> Messenger::sendMessage() {
    std::cout << "> ";
    while (std::getline(std::cin, m_message) && m_message != "/exit") {
        handleCommand();
        if (m_message.find_first_not_of(" \t") == std::string::npos) {
            std::cout << "> ";
            continue;
        }
        if (!db.sendMessage(m_nickname, m_message)) {
            std::cout << "Failed to send message!";
            return std::unexpected(MessageErrors::FailedToSend);
        }

        m_message.clear();
        std::cout << "> ";
    }

    if (!std::cin) {
        return std::unexpected(MessageErrors::InputFailed);
    }

    return {};
}

void Messenger::handleCommand() {
    static const std::unordered_map<std::string, std::function<void(Messenger &)> > commands{
        {"/history", [](Messenger &self) { self.showHistory().value(); }},
        {"/help", [](Messenger &self) { self.displayMenu().value(); }},
        {"/clean", [](Messenger &self) { self.cleanMessages(); }}
    };

    if (auto it = commands.find(m_message); it != commands.end()) {
        it->second(*this);
    }
}

std::expected<void, MessageErrors> Messenger::showHistory() {
    db.fetchHistory();

    return {};
}

std::expected<void, MessageErrors> Messenger::displayMenu() {
    std::cout << "Use '/' prefix to use commands \n";
    std::cout << "Available commands: \n";
    std::cout << "  /clean - cleanup messages in database \n";
    std::cout << "  /exit  - exit current session and close client \n";
    std::cout << "  /history  - fetch history of chat \n";
    std::cout << "  /help  - display this menu \n";

    return {};
}
