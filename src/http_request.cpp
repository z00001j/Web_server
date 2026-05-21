#include "http_request.h"

bool parseRequest(const std::string& raw, HttpRequest& req) {
    size_t pos = 0;

    // 解析请求行
    size_t lineEnd = raw.find("\r\n", pos);
    if (lineEnd == std::string::npos) return false;

    std::string requestLine = raw.substr(pos, lineEnd - pos);
    pos = lineEnd + 2;

    // 解析 Method
    size_t space1 = requestLine.find(' ');
    if (space1 == std::string::npos) return false;
    req.method = requestLine.substr(0, space1);

    // 解析 Path
    size_t space2 = requestLine.find(' ', space1 + 1);
    if (space2 == std::string::npos) return false;
    req.path = requestLine.substr(space1 + 1, space2 - space1 - 1);

    // 解析 Version
    req.version = requestLine.substr(space2 + 1);

    // 解析请求头
    while (true) {
        lineEnd = raw.find("\r\n", pos);
        if (lineEnd == std::string::npos) break;

        std::string line = raw.substr(pos, lineEnd - pos);
        pos = lineEnd + 2;

        if (line.empty()) break;  // 空行表示头部结束

        size_t colon = line.find(':');
        if (colon != std::string::npos) {
            std::string key = line.substr(0, colon);
            std::string value = line.substr(colon + 1);
            while (!value.empty() && value[0] == ' ') value.erase(0, 1);
            req.headers[key] = value;
        }
    }

    // 解析请求体
    if (pos < raw.length()) {
        req.body = raw.substr(pos);
    }

    return true;
}