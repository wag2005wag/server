#include "epoll.h"
#include "connect.h"
#include <vector>
#include <iostream>
#include <strings.h>  
#include <unistd.h>   

#define READ_BUFFER 1024  

void new_connection(int sockfd, Epoll *ep);
void deal_read(int sockfd);

int main() {
    Connection *conn = new Connection();  
    Epoll *ep = new Epoll();  
    ep->add(conn->sockfd, EPOLLIN | EPOLLET);
    
    while(true) {
        std::vector<epoll_event> events = ep->get();
        for (auto it = events.begin(); it != events.end(); ++it) {
            if (it->data.fd == conn->sockfd) {  
                new_connection(conn->sockfd, ep);
            } else {
                deal_read(it->data.fd);  
            }
        }
    }
    
    delete conn;
    delete ep;
    return 0;
}

void new_connection(int sockfd, Epoll *ep) {
    struct sockaddr_in client;
    socklen_t size = sizeof(client); 
    int client_sockfd = accept(sockfd, (sockaddr*)&client, &size);
    errif(client_sockfd == -1, "accept error");
    
    Connection::setnonblocking(client_sockfd);  
    ep->add(client_sockfd, EPOLLIN | EPOLLET);
    std::cout << "new connection" << std::endl;
}

void deal_read(int sockfd) {
    char buf[READ_BUFFER];  
    while(true) {
        bzero(&buf, sizeof(buf));
        ssize_t bytes_read = read(sockfd, buf, sizeof(buf));
        if (bytes_read > 0) {
            printf("message from client fd %d: %s\n", sockfd, buf);
            write(sockfd, buf, sizeof(buf));
        } else if (bytes_read == -1 && errno == EINTR) {
            printf("continue reading");
            continue;
        } else if (bytes_read == -1 && ((errno == EAGAIN) || (errno == EWOULDBLOCK))) {
            printf("finish reading once, errno: %d\n", errno);
            break;
        } else if (bytes_read == 0) {
            printf("EOF, client fd %d disconnected\n", sockfd);
            close(sockfd);
            break;
        }
    }
}