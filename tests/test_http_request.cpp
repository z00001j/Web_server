#include <gtest/gtest.h>
#include "http_request.h"

TEST(HttpRequestTest, ParseSimpleGetRequest) {
    std::string raw =
        "GET /index.html HTTP/1.1\r\n"
        "Host: localhost:8080\r\n"
        "Connection: keep-alive\r\n"
        "\r\n";

    HttpRequest req;
    EXPECT_TRUE(parseRequest(raw, req));
    EXPECT_EQ(req.method, "GET");
    EXPECT_EQ(req.path, "/index.html");
    EXPECT_EQ(req.version, "HTTP/1.1");
    EXPECT_EQ(req.headers["Host"], "localhost:8080");
    EXPECT_EQ(req.headers["Connection"], "keep-alive");
    EXPECT_TRUE(req.body.empty());
}

TEST(HttpRequestTest, ParsePostWithBody) {
    std::string raw =
        "POST /submit HTTP/1.1\r\n"
        "Host: localhost:8080\r\n"
        "Content-Length: 9\r\n"
        "\r\n"
        "name=john";

    HttpRequest req;
    EXPECT_TRUE(parseRequest(raw, req));
    EXPECT_EQ(req.method, "POST");
    EXPECT_EQ(req.path, "/submit");
    EXPECT_EQ(req.body, "name=john");
}

TEST(HttpRequestTest, InvalidRequest) {
    std::string raw = "INVALID REQUEST\r\n";
    HttpRequest req;
    EXPECT_FALSE(parseRequest(raw, req));
}

TEST(HttpRequestTest, MultipleHeaders) {
    std::string raw =
        "GET / HTTP/1.1\r\n"
        "Host: example.com\r\n"
        "Accept: text/html\r\n"
        "Accept-Language: zh-CN\r\n"
        "\r\n";

    HttpRequest req;
    EXPECT_TRUE(parseRequest(raw, req));
    EXPECT_EQ(req.headers.size(), 3u);
    EXPECT_EQ(req.headers["Host"], "example.com");
    EXPECT_EQ(req.headers["Accept"], "text/html");
    EXPECT_EQ(req.headers["Accept-Language"], "zh-CN");
}