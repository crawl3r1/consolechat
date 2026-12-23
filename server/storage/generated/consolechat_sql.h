#pragma once
namespace sql {
inline constexpr const char* clean_messages = R"SQL(DELETE FROM messages;)SQL";
inline constexpr const char* insert_message = R"SQL(INSERT INTO messages (sender, body)
VALUES (?, ?))SQL";
inline constexpr const char* schema = R"SQL(CREATE TABLE IF NOT EXISTS messages
(
    id      INTEGER PRIMARY KEY,
    sender  TEXT    NOT NULL,
    body    TEXT    NOT NULL,
    sent_at INTEGER NOT NULL DEFAULT (unixepoch())
);)SQL";
inline constexpr const char* select_history = R"SQL(SELECT sender, body
FROM messages
ORDER BY id DESC
LIMIT ?)SQL";
}
