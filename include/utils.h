#ifndef UTILS_H
#define UTILS_H

int setNonBlocking(int fd);
void addfd(int epollFd, int fd, bool enableET);

#endif