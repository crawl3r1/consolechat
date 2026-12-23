CREATE TABLE IF NOT EXISTS messages
(
    id      INTEGER PRIMARY KEY,
    sender  TEXT    NOT NULL,
    body    TEXT    NOT NULL,
    sent_at INTEGER NOT NULL DEFAULT (unixepoch())
);