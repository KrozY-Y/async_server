#ifndef ECHO_HANDLER_HPP
#define ECHO_HANDLER_HPP

#include "handlers/handler_interface.hpp"


class EchoHandler : public IRequestHandler {
public:
    boost::asio::awaitable<std::string> handle_request(const std::string& raw_request) override;
};

#endif 
