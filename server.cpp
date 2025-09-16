#include "epoll.h"
#include "connect.h"
#include <vector>
#include <iostream>
#include<string>
#include <strings.h>  
#include <unistd.h>   
#include"channel.h"
#include"buffer.h"
#define READ_BUFFER 1024  

void new_connection(int sockfd, Epoll *ep);
void deal_read(int sockfd);
void loop(Epoll *ep);

int main() {
    Connection *conn = new Connection();  
    Epoll *ep = new Epoll();  
    channel *serv_channel=new channel(ep,conn->sockfd);
    serv_channel->set_event(EPOLLIN | EPOLLET);
    serv_channel->set_callback(std::bind(&new_connection, conn->sockfd,ep));
    serv_channel->add();
    loop(ep);
    
    delete conn;
    delete ep;
    return 0;
}
void loop(Epoll *ep){
    while(1){
        std::vector<channel*>events=ep->get();
        for(auto it=events.begin();it!=events.end();it++){
            (*it)->callback();
        }
    }
}

void new_connection(int sockfd, Epoll *ep) {
    struct sockaddr_in client;
    socklen_t size = sizeof(client); 
    int client_sockfd = accept(sockfd, (sockaddr*)&client, &size);
    errif(client_sockfd == -1, "accept error");
    
    Connection::setnonblocking(client_sockfd);  
    channel *client_channel=new channel(ep,client_sockfd);
    client_channel->set_callback(std::bind(&deal_read, client_sockfd));
    client_channel->set_event(EPOLLIN | EPOLLET);
    client_channel->add();
    std::cout << "new connection" << std::endl;
}

void deal_read(int sockfd) {
    char buf[READ_BUFFER];  
    buffer* read_buffer=new buffer();
    while(true) {

        bzero(&buf, sizeof(buf));
        ssize_t bytes_read = read(sockfd, buf, sizeof(buf));
        std::string str(buf);
        if (bytes_read > 0) {
            printf("message from client fd %d: %s\n", sockfd, buf);
            read_buffer->write(str);
        } else if (bytes_read == -1 && errno == EINTR) {
            printf("continue reading");
            continue;
        } else if (bytes_read == -1 && ((errno == EAGAIN) || (errno == EWOULDBLOCK))) {
            printf("finish reading once, errno: %d\n", errno);
            write(sockfd,read_buffer->get().c_str(),read_buffer->get().size());
            break;
        } else if (bytes_read == 0) {
            printf("EOF, client fd %d disconnected\n", sockfd);
            close(sockfd);
            break;
        }
    }
}