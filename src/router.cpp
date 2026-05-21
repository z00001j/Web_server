#include "router.h"
#include "http_response.h"
#include <ctime>

std::string Router::route(const HttpRequest& req) {
    std::string path = req.path;

    if (path == "/" || path == "/index.html") {
        std::string html = R"(
<!DOCTYPE html>
<html>
<head>
    <meta charset="utf-8">
    <title>Web Server</title>
</head>
<body>
    <h1>🚀 Web Server 运行成功！</h1>
    <p>方法：)" + req.method + R"(</p>
    <p>路径：)" + req.path + R"(</p>
    <p>版本：)" + req.version + R"(</p>
    <hr>
    <h3>可用路由：</h3>
    <ul>
        <li><a href="/">/</a> - 首页</li>
        <li><a href="/hello">/hello</a> - 你好</li>
        <li><a href="/time">/time</a> - 时间</li>
        <li><a href="/echo">/echo?msg=xxx</a> - 回声</li>
    </ul>
</body>
</html>
        )";
        return HttpResponseBuilder::ok(html);
    }

    if (path == "/hello") {
        std::string html = "<html><body><h1>Hello, World!</h1>"
                           "<p>Web 服务器测试成功</p></body></html>";
        return HttpResponseBuilder::ok(html);
    }

    if (path == "/time") {
        time_t now = time(nullptr);
        std::string ts(ctime(&now));
        if (!ts.empty()) ts.pop_back();
        std::string json = "{\"time\": \"" + ts + "\"}";
        return HttpResponseBuilder::ok(json, "application/json");
    }

    if (path.find("/echo") == 0) {
        std::string msg = "Hello from echo!";
        size_t queryPos = path.find("?msg=");
        if (queryPos != std::string::npos) {
            msg = path.substr(queryPos + 5);
        }
        std::string html = "<html><body><h1>Echo</h1><p>" + msg + "</p></body></html>";
        return HttpResponseBuilder::ok(html);
    }

    return HttpResponseBuilder::notFound();
}