#pragma once
#include <iostream>

#include "boost/asio/ip/tcp.hpp"
#include "Session.h"


using namespace boost::asio::ip;
using namespace boost::asio;

class Server {
public:
    Server(io_context &ioContext, const short port) : m_acceptor(ioContext, tcp::endpoint(tcp::v4(), port)) {
        doAccept();
    }

private:
    void doAccept() {
        m_acceptor.async_accept([this](boost::system::error_code ec, tcp::socket socket) {
            if (!ec) {
                std::cout << "creating session on: " << socket.remote_endpoint().address().to_string() << ':' << socket.
                        remote_endpoint().port() << '\n';
                std::make_shared<session>(std::move(socket))->run();
            } else {
                std::cout << "error: " << ec.message() << '\n';
            }

            doAccept();
        });
    }

private:
    tcp::acceptor m_acceptor;
};
