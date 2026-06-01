
#include "ProtocolManager.hpp"
#include <iostream>

ProtocolManager::ProtocolManager(const std::string &ip_address, uint16_t port)
{
    try
    {
        // Inicializa o cliente UDP por baixo dos panos
        udpClient = std::make_unique<UDPClient>(ip_address, port);
    }
    catch (const std::exception &e)
    {
        std::cerr << "Falha ao inicializar protocolo de rede: " << e.what() << std::endl;
        throw; // Repassa o erro para o main tratar
    }
}

ProtocolManager::~ProtocolManager() = default;

bool ProtocolManager::sendCANFrames(const Packet10Frames &packet)
{
    if (!udpClient)
    {
        return false;
    }

    // Pede para o pacote gerar o buffer final de 130 bytes
    auto payload_to_send = packet.buildPayload();

    // Entrega o buffer para o cliente UDP disparar na rede
    return udpClient->sendData(payload_to_send);
}