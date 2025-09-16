#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include "util.h"
#include"buffer.h"
#include<string>

#define BUFFER_SIZE 1024 

int main() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    errif(sockfd == -1, "socket create error");

    struct sockaddr_in serv_addr;
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(8888);

    errif(connect(sockfd, (sockaddr*)&serv_addr, sizeof(serv_addr)) == -1, "socket connect error");
    std::string send_string;
    std::string rec_string;
    char buf[1024];
    while(true){
        std::getline(std::cin, send_string);
        send_string+="\n";
        ssize_t write_bytes = write(sockfd, send_string.c_str(), send_string.size());
        if(write_bytes == -1){
            printf("socket already disconnected, can't write any more!\n");
            break;
        }
        size_t sum=0;
        while (sum<send_string.size()){
        ssize_t read_bytes = read(sockfd, buf, sizeof(buf));
        if(read_bytes > 0){
            std::string temp(buf);
            rec_string+=temp;
            std::cout<<rec_string;
            sum+=temp.size();
            temp.clear();
            
        }else if(read_bytes == 0){
            printf("server socket disconnected!\n");
            break;
        }else if(read_bytes == -1){
            std::cout<<"disconnect";
            close(sockfd);
            errif(true, "socket read error");
        }
        bzero(buf,sizeof(buf));
        

    }
    send_string.clear();
    }
    close(sockfd);
    return 0;
}