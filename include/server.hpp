#ifndef SERVER_HPP
#define SERVER_HPP

#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <memory>
#include <atomic>

#include "handlers/handler_interface.hpp"

class Server {
public:
    Server(boost::asio::io_context& io_context, 
           unsigned short port,
           std::shared_ptr<IRequestHandler> handler);

    void start();
    
    void stop();

    bool is_running() const;

private:
    std::atomic<bool> is_running_{true};
    boost::asio::io_context& io_context_;
    boost::asio::ip::tcp::acceptor acceptor_;
    std::shared_ptr<IRequestHandler> handler_;
    boost::asio::awaitable<void> accept_loop();
};

#endif
