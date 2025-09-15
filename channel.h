#pragma once 
#include <sys/epoll.h>
#include"epoll.h"
#include<unistd.h>
#include <strings.h>
#include<functional>
class Epoll;
class channel{
    private:
        Epoll *ep;
        int fd;
        int event;
        
    public:
        std::function<void()>callback;
        channel(Epoll *ep,int fd){
            this->ep=ep;
            this->fd=fd;
            event=0;
        }
        int get_fd(){
            return fd;
        }
        void set_event(int event){
            this->event=event;
        }
        void add(){
            struct epoll_event ev;
            bzero(&ev, sizeof(ev));
            ev.data.ptr=this;
            ev.events=event;
            ev.data.fd=this->fd;
            epoll_ctl(ep->epfd, EPOLL_CTL_ADD, fd, &ev);
        }
        void modify(){
            struct epoll_event ev;
            bzero(&ev, sizeof(ev));
            ev.data.ptr=this;
            ev.events=event;
            ev.data.fd=this->fd;
            epoll_ctl(ep->epfd, EPOLL_CTL_MOD, fd, &ev);
        }
        void set_callback(std::function<void()>callback){
            this->callback=callback;
        }

        

};