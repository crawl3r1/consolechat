#pragma once
#include <iostream>
#include <set>

#include "boost/asio/ip/tcp.hpp"
#include "Session.h"
#include "../client/messenger/DatabaseManager.h"
#include "chat/ChatService.h"


using tcp = boost::asio::ip::tcp;

class Server {
public:
    /*
     * This right here actually binds 0.0.0.0 as the IP address of the host, thus the current LAN IP.
     * This helps other devices in the network connect to this server and do manipulations.
     */
    Server(boost::asio::io_context &ioContext, const short port, ChatService &chat) : m_acceptor(
            ioContext, tcp::endpoint(tcp::v4(), port)), m_chat(chat) {
        doAccept();
    }

private:
    void doAccept() {
        m_acceptor.async_accept([this](const boost::system::error_code &ec, tcp::socket socket) {
            if (!ec)
                m_chat.connect(std::make_shared<session>(std::move(socket)));

            doAccept();
        });
    }

private:
    tcp::acceptor m_acceptor;
    ChatService &m_chat;
};
