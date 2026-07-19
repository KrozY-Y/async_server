#include "handlers/echo_handler.hpp"
#include "logger.hpp"
#include <string>


boost::asio::awaitable<std::string> EchoHandler::handle_request(const std::string& raw_request){

    std::string path = "/";
    size_t start = raw_request.find(' ') + 1; 
    size_t end = raw_request.find(' ', start); 
    if (start != std::string::npos && end != std::string::npos) {
        path = raw_request.substr(start, end - start);
    }

    std::string body;
    if (path == "/") {
        body = "Hello, World!\n";
    } else if (path == "/status") {
        body = "Server is running fine!\n";
    } else {
        body = "404 Not Found\n";
    }

    std::string response;
    response += "HTTP/1.1 200 OK\r\n";
    response += "Content-Length: " + std::to_string(body.size()) + "\r\n";
    response += "Content-Type: text/plain\r\n";
    response += "Connection: keep-alive\r\n";
    response += "\r\n";
    response += body;
    LOG_INFO("Handled request: " + path + " → " + body);
    co_return response;
}
