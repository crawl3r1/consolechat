#include "messenger/Messenger.h"
#include "network/network.h"

int main() {
    try {
        Network network("127.0.0.1", "25000");
        Messenger messenger;

        while (auto message = messenger.sendMessage()) {
            network.send(message.value());
        }
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}
