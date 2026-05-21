#ifndef HTTP_RESPONSE_H
#define HTTP_RESPONSE_H

#include <string>

class HttpResponseBuilder {
public:
    static std::string ok(const std::string& content,
                          const std::string& contentType = "text/html");
    static std::string notFound();
    static std::string badRequest();
    static std::string serverError();
};

#endif