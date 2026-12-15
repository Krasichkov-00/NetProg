#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    const char* server_ip = (argc >= 2) ? argv[1] : "172.16.40.1";
    int port = (argc >= 3) ? std::stoi(argv[2]) : 7;
    std::string message = (argc >= 4) ? argv[3] : "Hello echo server";

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Ошибка создания сокета");
        return 1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(static_cast<uint16_t>(port));
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        std::cerr << "Некорректный IP-адрес: " << server_ip << "\n";
        close(sockfd);
        return 1;
    }

    if (connect(sockfd, reinterpret_cast<sockaddr*>(&server_addr), sizeof(server_addr)) < 0) {
        perror("Ошибка подключения к TCP-серверу");
        close(sockfd);
        return 1;
    }

    message += "\n";
    ssize_t sent = send(sockfd, message.c_str(), message.size(), 0);
    if (sent < 0) {
        perror("Ошибка отправки");
        close(sockfd);
        return 1;
    }

    char buffer[1024]{};
    ssize_t received = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    if (received < 0) {
        perror("Ошибка получения ответа");
        close(sockfd);
        return 1;
    }

    buffer[received] = '\0';
    std::cout << "Эхо-ответ от " << server_ip << ":" << port << " -> " << buffer;

    close(sockfd);
    return 0;
}
