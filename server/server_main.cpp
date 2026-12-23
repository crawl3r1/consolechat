#include "Server.h"
#include "boost/asio/io_context.hpp"

int main(int argc, char *argv[]) {
    boost::asio::io_context serverContext;
    DatabaseManager db;
    ChatService chat(db);
    Server server(serverContext, 25000, chat);
    std::thread serverThread([&serverContext] { serverContext.run(); });

    serverThread.join();
}
