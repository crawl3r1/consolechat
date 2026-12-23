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

inline const std::map<std::string, Command> &commands() {
    static const std::map<std::string, Command> table{
        {
            "/history", {
                "show recent messages", [](Context &c) {
                    if (auto history = c.db.fetchHistory())
                        for (const auto &line: *history)
                            c.client.deliver(line);
                    else
                        c.client.deliver("could not load history");
                }
            }
        },
    };

    return table;
}

inline void dispatch(session &client, const User &user, DatabaseManager &db, const std::string &line) {
    const auto space = line.find(' ');
    const auto name = line.substr(0, space);
    Context context{client, user, db, space == std::string::npos ? "" : line.substr(space + 1)};
    if (name == "/help") {
        for (const auto &[key, command]: commands())
            client.deliver(key + " " + command.help);
        client.deliver("/exit  leave the chat");
    } else if (auto it = commands().find(name); it != commands().end()) {
        it->second.run(context);
    } else {
        client.deliver("unknown command, try /help");
    }
}
