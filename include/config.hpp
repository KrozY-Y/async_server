#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <cstddef>
#include <string_view>

namespace config {

    inline constexpr int DEFAULT_PORT = 8080;
    inline constexpr std::string_view DEFAULT_HOST = "0.0.0.0";
    inline constexpr size_t BUFFER_SIZE = 4096;
    inline constexpr int BACKLOG = 100;

} 

#endif 
