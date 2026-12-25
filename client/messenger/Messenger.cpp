#include "Messenger.h"
#include <iostream>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace {
    std::string colorize(std::string message) {
        std::erase(message, '\x1b');

        const auto colon = message.find(": ");
        if (colon == std::string::npos) return message;

        static constexpr std::array colors{31, 32, 33, 34, 35, 36, 91, 92, 93, 94, 95, 96};
        const auto nickname = message.substr(0, colon);
        const int color = colors[std::hash<std::string>{}(nickname) % colors.size()];

        return std::format("\x1b[{}m{}\x1b[0m{}", color, nickname, message.substr(colon));
    }
}

Messenger::Messenger() {
#ifdef _WIN32
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(out, &mode))
        SetConsoleMode(out, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    CONSOLE_SCREEN_BUFFER_INFO info;
    if (GetConsoleScreenBufferInfo(out, &info))
        m_height = info.srWindow.Bottom - info.srWindow.Top + 1;
#endif
    std::cout << std::format("\x1b[2J\x1b[1;{}r", m_height - 1);
    drawPrompt();
}

Messenger::~Messenger() {
    std::cout << "\x1b[r" << std::format("\x1b[{};1H\n", m_height) << std::flush;
}

void Messenger::drawPrompt() {
    std::cout << std::format("\x1b[{};1H\x1b[2K> ", m_height) << std::flush;
}

std::optional<std::string> Messenger::readLine() {
    std::string line;
    while (std::getline(std::cin, line)) {
        {
            std::lock_guard lock(m_mutex);
            drawPrompt();
        }
        if (line == "/exit") break;
        if (!line.empty()) return line;
    }
    return std::nullopt;
}

void Messenger::print(const std::string &message) {
    std::lock_guard lock(m_mutex);
    const int bottom = m_height - 1;
    const int lines = 1 + static_cast<int>(std::ranges::count(message, '\n'));

    std::cout << "\x1b" "7";
    if (m_row < bottom)
        std::cout << std::format("\x1b[{};1H", m_row + 1);
    else
        std::cout << std::format("\x1b[{};1H\n", bottom);
    std::cout << colorize(message) << "\x1b" "8" << std::flush;

    m_row = std::min(m_row + lines, bottom);
}

std::expected<void, MessageErrors> Messenger::openSession(Network &network) {
    print("Enter nickname:");
    std::cout << std::format("\x1b[{};17H", m_row) << std::flush;

    const auto nickname = readLine();
    if (!nickname) return std::unexpected(MessageErrors::QueryFailed);

    m_nickname = *nickname;
    network.send(m_nickname);
    print("Opened a local session");
    displayMenu().value();
    return {};
}

std::expected<void, MessageErrors> Messenger::displayMenu() {
    print("Use '/' prefix to use commands\n"
      "Available commands:\n"
      "  /clean    - cleanup messages in database\n"
      "  /exit     - exit current session and close client\n"
      "  /history  - fetch history of chat\n"
      "  /help     - display this menu");

    return {};
}
