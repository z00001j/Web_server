#include "http_response.h"

std::string HttpResponseBuilder::ok(const std::string& content,
                                     const std::string& contentType) {
    std::string response = "HTTP/1.1 200 OK\r\n";
    response += "Content-Type: " + contentType + "; charset=utf-8\r\n";
    response += "Content-Length: " + std::to_string(content.size()) + "\r\n";
    response += "Connection: keep-alive\r\n";
    response += "Server: MyWebServer/1.0\r\n";
    response += "\r\n";
    response += content;
    return response;
}

std::string HttpResponseBuilder::notFound() {
    std::string body = "<html><body><h1>404 Not Found</h1></body></html>";
    std::string response = "HTTP/1.1 404 Not Found\r\n";
    response += "Content-Type: text/html; charset=utf-8\r\n";
    response += "Content-Length: " + std::to_string(body.size()) + "\r\n";
    response += "Connection: keep-alive\r\n";
    response += "Server: MyWebServer/1.0\r\n";
    response += "\r\n";
    response += body;
    return response;
}

std::string HttpResponseBuilder::badRequest() {
    std::string body = "<html><body><h1>400 Bad Request</h1></body></html>";
    std::string response = "HTTP/1.1 400 Bad Request\r\n";
    response += "Content-Type: text/html; charset=utf-8\r\n";
    response += "Content-Length: " + std::to_string(body.size()) + "\r\n";
    response += "Connection: close\r\n";
    response += "Server: MyWebServer/1.0\r\n";
    response += "\r\n";
    response += body;
    return response;
}

std::string HttpResponseBuilder::serverError() {
    std::string body = "<html><body><h1>500 Internal Server Error</h1></body></html>";
    std::string response = "HTTP/1.1 500 Internal Server Error\r\n";
    response += "Content-Type: text/html; charset=utf-8\r\n";
    response += "Content-Length: " + std::to_string(body.size()) + "\r\n";
    response += "Connection: close\r\n";
    response += "Server: MyWebServer/1.0\r\n";
    response += "\r\n";
    response += body;
    return response;
}