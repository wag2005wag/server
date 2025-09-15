#pragma once
#include <sys/epoll.h>
#include <vector>
#include <unistd.h>
#include "util.h"  
#define MAX 1024

class Epoll {  
    private:
        int epfd;
    public:
        Epoll() {
            epfd = epoll_create1(0);
            errif(epfd == -1, "epoll create error"); 
        }
        
        ~Epoll() {
            if (epfd != -1) {
                close(epfd);
            }
        }
        
        void add(int fd, int event) {
            struct epoll_event ev;
            ev.data.fd = fd;
            ev.events = event;
            errif(epoll_ctl(epfd, EPOLL_CTL_ADD, fd, &ev) == -1, "epoll add error");
        }
        
        std::vector<epoll_event> get() {
            std::vector<epoll_event> events(MAX); 
            int nfds = epoll_wait(epfd, events.data(), MAX, -1);
            errif(nfds == -1, "epoll wait error");
            events.resize(nfds);  
            return events;
        }
};