#pragma once
#include "../Session.h"
#include "../../client/messenger/DatabaseManager.h"
#include "../user/User.h"

struct Context {
    session &client;
    const User &user;
    DatabaseManager &db;
    std::string args;
};

struct Command {
    std::string help;
    std::function<void(Context &)> run;
};

inline void help(session &client, DatabaseManager &) {
    client.deliver("/help, /history, /clean, /exit");
}

inline void history(session &client, DatabaseManager &db) {
    auto lines = db.fetchHistory();
    if (!lines) return client.deliver("Could not load history!");
    for (const auto &line: *lines) client.deliver(line);
}

inline void clean(session &client, DatabaseManager &db) {
    client.deliver(db.cleanMessages() ? "Cleaned up history." : "Clean failed!");
}

inline void dispatch(session &client, DatabaseManager &db, const std::string &name) {
    static const std::unordered_map<std::string, void (*)(session &, DatabaseManager &)> commands{
        {"/help", help},
        {"/history", history},
        {"/clean", clean},
    };

    if (auto it = commands.find(name); it != commands.end())
        it->second(client, db);
    else
        client.deliver("unknown command, try /help");
}
