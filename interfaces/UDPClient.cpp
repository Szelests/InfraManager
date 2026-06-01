#include "UDPClient.hpp"
#include <cstring>

UDPClient::UDPClient(const std::string &ip_address, uint16_t port)
{
#ifdef _WIN32
    // O Windows exige inicialização da API Winsock antes de usar a rede
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        throw std::runtime_error("Erro ao inicializar o Winsock.");
    }
#endif

    // 1. Cria o File Descriptor do Socket UDP
#ifdef _WIN32
    sockfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sockfd == INVALID_SOCKET)
    {
        WSACleanup();
        throw std::runtime_error("Erro ao criar o socket UDP no Windows.");
    }
#else
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
    {
        throw std::runtime_error("Erro ao criar o socket UDP no Linux.");
    }
#endif

    // 2. Prepara a estrutura do endereço de destino
    std::memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);

    // Converte a string do IP para o formato binário de rede
    if (inet_pton(AF_INET, ip_address.c_str(), &server_addr.sin_addr) <= 0)
    {
        // Se der erro, precisamos fechar e limpar tudo corretamente
#ifdef _WIN32
        closesocket(sockfd);
        WSACleanup();
#else
        close(sockfd);
#endif
        throw std::runtime_error("IP invalido ou nao suportado.");
    }
}

UDPClient::~UDPClient()
{
    // Garante que o socket seja fechado e a API limpa quando a classe for destruída
#ifdef _WIN32
    if (sockfd != INVALID_SOCKET)
    {
        closesocket(sockfd);
    }
    WSACleanup();
#else
    if (sockfd >= 0)
    {
        close(sockfd);
    }
#endif
}