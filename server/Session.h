#pragma once
#include <deque>
#include <iostream>
#include <memory>
#include <boost/asio.hpp>


class session : public std::enable_shared_from_this<session> {
    using tcp = boost::asio::ip::tcp;

public:
    using MessageHandler = std::function<void(const std::shared_ptr<session> &, const std::string &)>;
    using CloseHandler = std::function<void(const std::shared_ptr<session> &)>;

    explicit session(tcp::socket socket) : m_socket(std::move(socket)) {
    }

    void run(MessageHandler onMessage, CloseHandler onClose) {
        m_onMessage = std::move(onMessage);
        m_onClose = std::move(onClose);
        waitForRequest();
    }

    void deliver(const std::string &text) {
        const bool idle = m_outbox.empty();
        m_outbox.push_back(text + '\0');
        if (idle) doWrite();
    }

private:
    void waitForRequest() {
        auto self(shared_from_this());

        boost::asio::async_read_until(m_socket, m_buffer, '\0',
                                      [this, self](boost::system::error_code ec, std::size_t) {
                                          if (ec) {
                                              if (ec != boost::asio::error::eof) {
                                                  std::cout << "error: " << ec.message() << '\n';
                                              }
                                              m_onClose(self);
                                              return;
                                          }
                                          std::istream is(&m_buffer);
                                          std::string line;
                                          std::getline(is, line, '\0');
                                          m_onMessage(self, line);
                                          waitForRequest();
                                      });
    }

    void doWrite() {
        auto self = shared_from_this();
        boost::asio::async_write(m_socket, boost::asio::buffer(m_outbox.front()),
                                 [this, self](boost::system::error_code ec, std::size_t) {
                                     if (ec) {
                                         m_onClose(self);
                                         return;
                                     }
                                     m_outbox.pop_front();
                                     if (!m_outbox.empty()) doWrite();
                                 });
    }

private:
    tcp::socket m_socket;
    boost::asio::streambuf m_buffer{64 * 1024};
    std::deque<std::string> m_outbox;
    MessageHandler m_onMessage;
    CloseHandler m_onClose;
};
