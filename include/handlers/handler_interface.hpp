#ifndef HANDLER_INTERFACE_HPP
#define HANDLER_INTERFACE_HPP

#include <string>
#include <boost/asio/awaitable.hpp>

class IRequestHandler {
public:
    virtual ~IRequestHandler() = default;

    virtual boost::asio::awaitable<std::string> handle_request(const std::string& raw_request) = 0;
};

#endif 
