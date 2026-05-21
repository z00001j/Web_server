#include <gtest/gtest.h>
#include "router.h"
#include "http_request.h"

// 辅助函数
static HttpRequest makeRequest(const std::string& method, const std::string& path) {
    HttpRequest req;
    req.method = method;
    req.path = path;
    req.version = "HTTP/1.1";
    return req;
}

TEST(RouterTest, RootRoute) {
    std::string resp = Router::route(makeRequest("GET", "/"));
    EXPECT_NE(resp.find("200 OK"), std::string::npos);
    EXPECT_NE(resp.find("Web Server"), std::string::npos);
}

TEST(RouterTest, HelloRoute) {
    std::string resp = Router::route(makeRequest("GET", "/hello"));
    EXPECT_NE(resp.find("200 OK"), std::string::npos);
    EXPECT_NE(resp.find("Hello, World!"), std::string::npos);
}

TEST(RouterTest, TimeRoute) {
    std::string resp = Router::route(makeRequest("GET", "/time"));
    EXPECT_NE(resp.find("200 OK"), std::string::npos);
    EXPECT_NE(resp.find("application/json"), std::string::npos);
}

TEST(RouterTest, EchoRoute) {
    std::string resp = Router::route(makeRequest("GET", "/echo?msg=test"));
    EXPECT_NE(resp.find("200 OK"), std::string::npos);
    EXPECT_NE(resp.find("test"), std::string::npos);
}

TEST(RouterTest, NotFoundRoute) {
    std::string resp = Router::route(makeRequest("GET", "/notexist"));
    EXPECT_NE(resp.find("404 Not Found"), std::string::npos);
}