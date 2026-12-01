#include "LoggingProxy.h"
#include <iostream>

void LoggingProxy::log(LogSource source, const std::string& message) {
    std::string prefix;
    switch (source) {
        case LogSource::ORDER:    prefix = "[ORDER] "; break;
        case LogSource::DELIVERY: prefix = "[DELIVERY] "; break;
        case LogSource::DISCOUNT: prefix = "[DISCOUNT] "; break;
        case LogSource::MANAGER:  prefix = "[MANAGER] "; break;
    }
    std::cout << prefix << message << "\n";
}
