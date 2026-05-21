#ifndef ROUTER_H
#define ROUTER_H

#include "http_request.h"
#include <string>

class Router {
public:
    static std::string route(const HttpRequest& req);
};

#endif