#include "boost/asio.hpp"
#include "client/messenger/Messenger.h"
#include "server/Server.h"

int main() {
    // Server
    io_context serverContext;
    Server server(serverContext, 25000);
    std::thread serverThread([&serverContext] { serverContext.run(); });

    {
        io_context io_context;
        tcp::socket socket(io_context);
        tcp::resolver resolver(io_context);

        connect(socket, resolver.resolve("127.0.0.1", "25000"));

        Messenger messenger;
        DatabaseManager dbm;
        messenger.sendMessage().value();

        std::string data("some client data ...");
        auto result = write(socket, buffer(data.c_str(), data.size() + 1));
        std::cout << "data sent: " << data.length() << '/' << result << '\n';

        boost::system::error_code ec;
        socket.shutdown(tcp::socket::shutdown_both, ec);
        socket.close();
    }

    serverThread.join();
    return 0;
}
