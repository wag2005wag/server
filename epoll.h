#pragma once
#include <sys/epoll.h>
#include <vector>
#include <unistd.h>
#include "util.h"  
#define MAX 1024
class channel;
class Epoll {  
    public:
        int epfd;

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
        
        std::vector<channel*> get() {
            std::vector<epoll_event> events(MAX); 
            int nfds = epoll_wait(epfd, events.data(), MAX, -1);
            errif(nfds == -1, "epoll wait error");
            events.resize(nfds);  
            std::vector<channel*>result;
            for(size_t i=0;i<events.size();i++){
                result.push_back((channel*)events[i].data.ptr);
            }
            return result;
        }
};