#include <SQLiteCpp/SQLiteCpp.h>
#include <iostream>
#include "generated/consolechat_sql.h"
#include "messenger/Messenger.h"

int main() {
    Messenger messenger;
    DatabaseManager dbm;
    messenger.sendMessage().value();
}
