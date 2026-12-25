#include <iostream>
#include <thread>

#include "messenger/Messenger.h"
#include "network/network.h"

int main() {
    try {
        /*
         *  In order to make it actually work on local server across multiple devices,
         *  just change host field to LAN IP address of your host computer (hint: ipconfig),
         *  that way it will become accessible from multiple devices.
         */
        Network network("127.0.0.1", "25000");
        Messenger messenger;
        if (!messenger.openSession(network)) return 0;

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
