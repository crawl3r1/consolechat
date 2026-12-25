#include <thread>

#include "messenger/Messenger.h"
#include "network/network.h"

int main() {
    try {
        Network network("127.0.0.1", "25000");
        Messenger messenger(network);

        std::jthread receiver([&] {
            while (auto message = network.receive()) {
                messenger.print(*message);
            }
            messenger.print("disconnected, type /exit to quit");
        });

        while (auto line = messenger.readLine()) {
            network.send(*line);
        }

        network.finish();
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}
