#include "server.h"

int main() {
    WebServer server(8080);
    server.start();
    return 0;
}