#include "messenger/Messenger.h"

int main() {
    Messenger messenger;
    DatabaseManager dbm;
    messenger.sendMessage().value();
}
