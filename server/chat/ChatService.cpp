#include "ChatService.h"
#include "Commands.h"
#include "../../client/messenger/DatabaseManager.h"

void ChatService::connect(const std::shared_ptr<session> &client) {
    m_users.emplace(client, User{});
    client->run(
        [this](const auto &from, const std::string &line) { handle(from, line); },
        [this](const auto &gone) { m_users.erase(gone); });
}

void ChatService::handle(const std::shared_ptr<session> &from, const std::string &line) {
    const auto it = m_users.find(from);
    if (it == m_users.end()) return;

    User &user = it->second;
    if (user.nickname.empty())
        user.nickname = line;
    else if (line.starts_with('/'))
        dispatch(*from, user, m_db, line);
    else
        post(*from, user, line);
}

void ChatService::post(session &from, const User &user, const std::string &text) {
    if (!m_db.sendMessage(user.nickname, text)) {
        from.deliver("message not saved");
        return;
    }
    for (const auto &[client, other]: m_users)
        if (!other.nickname.empty())
            client->deliver(user.nickname + ": " + text);
}
