#include <gtest/gtest.h>
#include "http_response.h"

TEST(HttpResponseTest, OkResponse) {
    std::string resp = HttpResponseBuilder::ok("Hello");
    EXPECT_NE(resp.find("200 OK"), std::string::npos);
    EXPECT_NE(resp.find("Content-Type: text/html"), std::string::npos);
    EXPECT_NE(resp.find("Hello"), std::string::npos);
}

TEST(HttpResponseTest, JsonResponse) {
    std::string resp = HttpResponseBuilder::ok("{}", "application/json");
    EXPECT_NE(resp.find("application/json"), std::string::npos);
}

TEST(HttpResponseTest, NotFoundResponse) {
    std::string resp = HttpResponseBuilder::notFound();
    EXPECT_NE(resp.find("404 Not Found"), std::string::npos);
    EXPECT_NE(resp.find("<h1>404"), std::string::npos);
}

TEST(HttpResponseTest, BadRequestResponse) {
    std::string resp = HttpResponseBuilder::badRequest();
    EXPECT_NE(resp.find("400 Bad Request"), std::string::npos);
    EXPECT_NE(resp.find("Connection: close"), std::string::npos);
}

TEST(HttpResponseTest, ServerErrorResponse) {
    std::string resp = HttpResponseBuilder::serverError();
    EXPECT_NE(resp.find("500 Internal Server Error"), std::string::npos);
}