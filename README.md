# 🌐 C++ Web Server

基于 Linux epoll 的高并发 C++ Web 服务器，支持 HTTP/1.1 协议。

## ✨ 功能特性

- **高并发**：基于 epoll + 非阻塞 I/O + ET 模式
- **HTTP/1.1**：支持 Keep-Alive 长连接
- **路由系统**：灵活的路由分发
- **模块化设计**：头文件/源文件/测试完全分离
- **单元测试**：Google Test 完整覆盖
- **CMake 构建**：跨平台构建支持

## 🚀 快速开始

### 环境要求

- Linux 操作系统
- C++11 或更高版本
- CMake >= 3.10

### 编译运行

\`\`\`bash
# 克隆项目
git clone https://github.com/你的用户名/webserver.git
cd webserver

# 编译
mkdir build && cd build
cmake ..
make

# 运行
./webserver

# 访问
curl http://localhost:8080/
\`\`\`

### 运行测试

\`\`\`bash
cd build
ctest --output-on-failure
\`\`\`

## 📁 项目结构

\`\`\`
webserver/
├── include/           # 头文件
│   ├── server.h
│   ├── http_request.h
│   ├── http_response.h
│   ├── router.h
│   └── utils.h
├── src/               # 源文件
│   ├── main.cpp
│   ├── server.cpp
│   ├── http_request.cpp
│   ├── http_response.cpp
│   ├── router.cpp
│   └── utils.cpp
├── tests/             # 测试文件
│   ├── test_http_request.cpp
│   ├── test_http_response.cpp
│   ├── test_router.cpp
│   └── test_utils.cpp
└── CMakeLists.txt
\`\`\`

## 🔧 可用路由

| 路由 | 说明 |
|------|------|
| `/` | 首页 |
| `/hello` | Hello World |
| `/time` | 当前时间 (JSON) |
| `/echo?msg=xxx` | 回声测试 |

## 📚 涉及技术

- **I/O 多路复用**：epoll (ET 模式)
- **网络编程**：Socket API、TCP/IP
- **HTTP 协议**：请求解析、响应构建
- **C++ 编程**：面向对象、STL、C++11
- **单元测试**：Google Test
- **构建系统**：CMake

## 📝 待实现

- [ ] 线程池
- [ ] 静态文件服务
- [ ] 日志系统
- [ ] 定时器（处理超时连接）
- [ ] POST 表单解析
- [ ] 压力测试 (WebBench)

## 📄 许可证

MIT License