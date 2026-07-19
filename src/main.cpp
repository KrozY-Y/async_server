#define BOOST_ASIO_HAS_CO_AWAIT 1

#include <boost/asio/io_context.hpp>
#include <boost/asio/co_spawn.hpp>
#include <memory>
#include <signal.h>

#include "server.hpp"
#include "handlers/echo_handler.hpp"
#include "config.hpp"
#include "logger.hpp"

std::unique_ptr<Server> g_server;

void signal_handler(int signal) {
    if (signal == SIGTERM || signal == SIGINT){
        LOG_WARN("Received shutdown signal, stopping server...");
    if (g_server) {
        g_server->stop();
    }
    }
}

int main() {
    try {
        Logger::instance().init("server.log", 10);

        signal(SIGINT, signal_handler);
        signal(SIGTERM, signal_handler);

        boost::asio::io_context io_context;

        auto handler = std::make_shared<EchoHandler>();

        g_server = std::make_unique<Server>(io_context, config::DEFAULT_PORT, handler);
        g_server->start();

        LOG_INFO("Server running on port: " + std::to_string(config::DEFAULT_PORT));
        LOG_INFO("Press Ctrl+C to stop");

        io_context.run();

        LOG_INFO("Server stopped successfully");

    } catch (const std::exception& e) {
        LOG_ERROR("Main exception: " + std::string(e.what()));
        return 1;
    }
    return 0;
}
