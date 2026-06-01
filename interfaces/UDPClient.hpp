#ifndef UDP_CLIENT_HPP
#define UDP_CLIENT_HPP

#include <string>
#include <array>
#include <vector>
#include <stdexcept>
#include <iostream>
#include <cstdint>

// --- Chaveamento de OS (Windows vs Linux/POSIX) ---
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
// Se estiver usando o compilador MSVC (Visual Studio), isso já linka a biblioteca automaticamente:
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

class UDPClient
{
private:
    // No Windows o file descriptor é do tipo SOCKET, no Linux é int
#ifdef _WIN32
    SOCKET sockfd;
#else
    int sockfd;
#endif

    struct sockaddr_in server_addr;

public:
    UDPClient(const std::string &ip_address, uint16_t port);
    ~UDPClient();

    // Método de envio via template para aceitar nosso std::array de forma limpa
    template <std::size_t N>
    bool sendData(const std::array<uint8_t, N> &data)
    {
        // O cast para 'const char*' garante compatibilidade com o Winsock,
        // e é perfeitamente válido no POSIX/Linux também.
        int sent_bytes = sendto(sockfd, reinterpret_cast<const char *>(data.data()), data.size(), 0,
                                (const struct sockaddr *)&server_addr,
                                sizeof(server_addr));

        return sent_bytes == static_cast<int>(data.size());
    }
};

#endif // UDP_CLIENT_HPP