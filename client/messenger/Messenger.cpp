#include "Messenger.h"

Messenger::Messenger(Network& network) {
    openSession(network).value();
}

std::optional<std::string> Messenger::readLine() {
    std::string line;
    while (std::cout << "> " << std::flush && std::getline(std::cin, line)) {
        if (line == "/exit") break;
        if (!line.empty()) return line;
    }
    return std::nullopt;
}

void Messenger::print(const std::string &message) {
    std::cout << '\r' << message << "\n> " << std::flush;
}

std::expected<void, MessageErrors> Messenger::openSession(Network& network) {
    std::cout << "Enter nickname:";
    std::getline(std::cin, m_nickname);
    network.send(m_nickname);

    if (!std::cin) {
        return std::unexpected(MessageErrors::QueryFailed);
    }
    std::cout << "Opened a local session. \n";
    displayMenu().value();

    return {};
}

void Messenger::cleanMessages() const {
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
        {"/help", [](Messenger &self) { displayMenu().value(); }},
        {"/clean", [](Messenger &self) { self.cleanMessages(); }}
    };

    if (auto it = commands.find(m_message); it != commands.end()) {
        it->second(*this);
    }
}

std::expected<void, MessageErrors> Messenger::showHistory() {
    std::vector<std::string> result = db.fetchHistory().value();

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
