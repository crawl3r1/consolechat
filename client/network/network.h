#pragma once
#include "boost/asio.hpp"

class Network {
    using tcp = boost::asio::ip::tcp;

public:
    Network(const std::string &host, const std::string &port) {
        tcp::resolver resolver(m_ioContext);
        boost::asio::connect(m_socket, resolver.resolve(host, port));
    };

    void send(const std::string &message) {
        boost::asio::write(m_socket, boost::asio::buffer(message.c_str(), message.size() + 1));
    }

    std::optional<std::string> receive() {
        boost::system::error_code ec;
        boost::asio::read_until(m_socket, m_buffer, '\0', ec);
        if (ec) return std::nullopt;

        std::istream is(&m_buffer);
        std::string message;
        std::getline(is, message, '\0');
        return message;
    }

    void finish() {
        boost::system::error_code ec;
        m_socket.shutdown(tcp::socket::shutdown_send, ec);
    }

private:
    boost::asio::io_context m_ioContext;
    tcp::socket m_socket{m_ioContext};
    boost::asio::streambuf m_buffer;
};
