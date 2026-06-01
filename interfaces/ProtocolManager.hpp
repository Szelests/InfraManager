
#ifndef PROTOCOL_MANAGER_HPP
#define PROTOCOL_MANAGER_HPP

#include <string>
#include <memory>
#include "UDPClient.hpp"
#include "../packages/CAN/Packet10Frames.hpp"

class ProtocolManager
{
private:
    // Usamos um ponteiro inteligente para gerenciar o ciclo de vida do cliente de rede
    std::unique_ptr<UDPClient> udpClient;

public:
    // Construtor: Inicializa a conexão de rede desejada
    ProtocolManager(const std::string &ip_address, uint16_t port);

    // Destrutor padrão
    ~ProtocolManager();

    // Método de abstração: Recebe o super pacote e o despacha
    bool sendCANFrames(const Packet10Frames &packet);
};

#endif // PROTOCOL_MANAGER_HPP