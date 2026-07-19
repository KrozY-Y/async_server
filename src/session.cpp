#define BOOST_ASIO_HAS_CO_AWAIT 1

#include <boost/asio.hpp>
#include <boost/asio/awaitable.hpp>
#include <boost/asio/use_awaitable.hpp>
#include <boost/asio/co_spawn.hpp>

#include "server.hpp"
#include "session.hpp"
#include "logger.hpp"

Session::Session(boost::asio::ip::tcp::socket socket, std::shared_ptr<IRequestHandler> handler, Server* server)
    : socket_(std::move(socket)),
      handler_(std::move(handler)),
      server_(server) {}

void Session::start() {
    boost::asio::co_spawn(
        socket_.get_executor(),
        do_session_loop(),
        boost::asio::detached
    );
}

boost::asio::awaitable<void> Session::do_session_loop() {
    auto self = shared_from_this();

    if(!server_->is_running()){
        LOG_INFO("Session skipped");
        co_return;
    }
    try {
        while (server_->is_running()) {
            std::string request = co_await read_request();

            if(request.empty()){
                LOG_INFO("Client disconnected, closing session");
                break;
            }
            
            std::string response = co_await handler_->handle_request(request);
            co_await write_response(response);
        }
        LOG_INFO("Session finished gracefully");
    } catch (const std::exception& e) {
        LOG_ERROR("Session error: "+ std::string(e.what()));
    }
}

boost::asio::awaitable<std::string> Session::read_request() {
    boost::system::error_code ec;
    size_t bytes_read = co_await socket_.async_read_some(
        boost::asio::buffer(buffer_),
        boost::asio::redirect_error(boost::asio::use_awaitable, ec)
    );

    if (ec == boost::asio::error::eof) {
        co_return "";
    } else if (ec) {
        LOG_ERROR("Read error: " + ec.message());
        co_return "";
    }

    LOG_INFO("Read " + std::to_string(bytes_read) + " bytes from client");
    co_return std::string(buffer_.data(), bytes_read);
}

boost::asio::awaitable<void> Session::write_response(const std::string& response) {
    co_await boost::asio::async_write(
        socket_,
        boost::asio::buffer(response),
        boost::asio::use_awaitable
    );
    LOG_INFO("Sent response (" + std::to_string(response.size()) + " bytes)");
}
