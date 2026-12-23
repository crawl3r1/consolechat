#pragma once
#include "boost/asio/io_context.hpp"
#include "boost/asio/write.hpp"
#include "boost/asio/ip/tcp.hpp"
#include "boost/asio/connect.hpp"

using namespace boost::asio;
using namespace boost::asio::ip;

class Network {
public:
    Network(const std::string &host, const std::string &port) {
        tcp::resolver resolver(m_ioContext);
        connect(m_socket, resolver.resolve(host, port));
    };

    void send(const std::string &message) {
        boost::asio::write(m_socket, boost::asio::buffer(message.c_str(), message.size() + 1));
    }

private:
    io_context m_ioContext;
    tcp::socket m_socket{m_ioContext};
};
