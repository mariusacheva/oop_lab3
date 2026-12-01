#ifndef LOGGING_PROXY_H
#define LOGGING_PROXY_H

#include <string>

enum class LogSource {
    ORDER,
    DELIVERY,
    DISCOUNT,
    MANAGER
};

class LoggingProxy {
public:
    static void log(LogSource source, const std::string& message);
};

#endif
