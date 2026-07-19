#ifndef SESSION_HPP
#define SESSION_HPP

#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/awaitable.hpp>
#include <memory>
#include <array>

#include "config.hpp"
#include "handlers/handler_interface.hpp"

class Server;
// enable_shared_from_this линкует счетчики shared_ptr в один чтобы не вызывали к удаленым обьектам
class Session : public std::enable_shared_from_this<Session> {
public:
    Session(boost::asio::ip::tcp::socket socket, 
        std::shared_ptr<IRequestHandler> handler,
    Server* server);
    
    void start();

private:
    boost::asio::ip::tcp::socket socket_;
    std::shared_ptr<IRequestHandler> handler_;
    std::array<char, config::BUFFER_SIZE> buffer_;
    Server* server_;
    boost::asio::awaitable<void> do_session_loop();
    
    boost::asio::awaitable<std::string> read_request();
    
    boost::asio::awaitable<void> write_response(const std::string& response);
};



#endif // SESSION_HPP
