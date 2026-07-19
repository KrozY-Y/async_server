#define BOOST_ASIO_HAS_CO_AWAIT 1

#include <boost/asio.hpp>
#include <boost/asio/awaitable.hpp>
#include <boost/asio/use_awaitable.hpp>
#include <boost/asio/co_spawn.hpp>

#include "server.hpp"
#include "session.hpp"
#include <iostream>
#include "logger.hpp"

Server::Server(boost::asio::io_context& io_context, 
               unsigned short port, 
               std::shared_ptr<IRequestHandler> handler)
    : io_context_(io_context),
      acceptor_(io_context, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port)),
      handler_(handler) {}


bool Server::is_running() const {
    return is_running_.load();
}

void Server::start() {
    boost::asio::co_spawn(io_context_, accept_loop(), boost::asio::detached);
}

boost::asio::awaitable<void> Server::accept_loop() {
    while (is_running_.load()) {
        boost::asio::ip::tcp::socket socket = 
            co_await acceptor_.async_accept(boost::asio::use_awaitable);
        
        LOG_INFO("New connection accepted");
        
        auto session = std::make_shared<Session>(std::move(socket), handler_, this);
        session->start();
    }
    LOG_INFO("Accept loop stopped, server is shutting down");
}

void Server::stop() {
    LOG_WARN("Stopping server...");
    is_running_ = false;

    boost::system::error_code ec;
    acceptor_.close(ec);
    LOG_INFO("Acceptor closed");

    auto timer = std::make_shared<boost::asio::steady_timer>(io_context_, std::chrono::seconds(3));
    timer->async_wait([this](const boost::system::error_code& ec){
        if(!ec){
            LOG_WARN("Shutdown timeout reached (3sec), forcing io_context to stop");
            io_context_.stop();
        }
    });
}


