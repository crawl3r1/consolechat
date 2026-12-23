SELECT sender, body
FROM messages
ORDER BY id DESC
LIMIT ?