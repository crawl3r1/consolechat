#include "Server.h"
#include "boost/asio/io_context.hpp"

int main(int argc, char *argv[]) {
    // Server
    boost::asio::io_context serverContext;
    Server server(serverContext, 25000);
    std::thread serverThread([&serverContext] { serverContext.run(); });

    serverThread.join();
}
