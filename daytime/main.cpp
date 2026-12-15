#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    const char* server_ip = (argc >= 2) ? argv[1] : "172.16.40.1";
    int port = (argc >= 3) ? std::stoi(argv[2]) : 13;
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Ошибка создания сокета");
        return 1;
    }

    timeval timeout{};
    timeout.tv_sec = 3;
    timeout.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(static_cast<uint16_t>(port));
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        std::cerr << "Некорректный IP-адрес: " << server_ip << "\n";
        close(sockfd);
        return 1;
    }

    const char* msg = "\n";
    ssize_t sent = sendto(sockfd, msg, std::strlen(msg), 0,
                          reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr));
    if (sent < 0) {
        perror("Ошибка отправки данных");
        close(sockfd);
        return 1;
    }

    char buffer[1024]{};
    socklen_t addr_len = sizeof(server_addr);
    ssize_t received = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0,
                                reinterpret_cast<sockaddr*>(&server_addr), &addr_len);
    if (received < 0) {
        perror("Ошибка получения ответа (возможно, сервер недоступен или нет ответа)");
        close(sockfd);
        return 1;
    }

    buffer[received] = '\0';
    std::cout << "Ответ от daytime-сервера (" << server_ip << ":" << port << "):\n" << buffer;

    close(sockfd);
    return 0;
}
