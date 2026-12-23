#pragma once
#include <iostream>
#include <memory>
#include <boost/asio.hpp>

using namespace boost::asio::ip;

class session : public std::enable_shared_from_this<session> {
public:
    session(tcp::socket socket) : m_socket(std::move(socket)) {
    }

    void run() {
        waitForRequest();
    }

private:
    void waitForRequest() {
        auto self(shared_from_this());

        boost::asio::async_read_until(m_socket, m_buffer, '\0',
                                      [this, self](boost::system::error_code ec, std::size_t) {
                                          if (!ec) {
                                              std::string data{
                                                  std::istreambuf_iterator<char>(&m_buffer),
                                                  std::istreambuf_iterator<char>()
                                              };

                                              std::cout << data << '\n';
                                              waitForRequest();
                                          } else if (ec == boost::asio::error::eof) {
                                              std::cout << "Client disconnected\n";
                                          } else {
                                              std::cout << "error: " << ec.message() << '\n';
                                          }
                                      });
    }

private:
    tcp::socket m_socket;
    boost::asio::streambuf m_buffer;
};
