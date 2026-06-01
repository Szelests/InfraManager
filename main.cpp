#include <iostream>
#include "protocols/CANMessage.hpp"
#include "packages/CAN/Packet10Frames.hpp"
#include "interfaces/ProtocolManager.hpp"

int main()
{
    try
    {
        // 1. Instancia o Gerenciador de Protocolos apontando para o próprio PC (Loopback)
        ProtocolManager comms("127.0.0.1", 5000);

        // 2. Instancia o Agregador de Frames
        Packet10Frames superPacket;

        // 3. Criação de Dados Falsos para o Teste
        std::array<uint8_t, 8> fake_payload = {0xAA, 0xBB, 0xCC, 0xDD, 0x11, 0x22, 0x33, 0x44};

        // 4. Criação de mensagens CAN
        CANMessage msg1(1, 8, 0x18DB33F1, fake_payload);
        CANMessage msg2(2, 8, 0x0CF00400, fake_payload);

        // 5. Adiciona ao pacote
        superPacket.addFrame(msg1);
        superPacket.addFrame(msg2);

        // 6. Despacha usando a abstração do Gerenciador
        if (comms.sendCANFrames(superPacket))
        {
            std::cout << "Super Pacote enviado com sucesso pelo Protocol Manager!" << std::endl;
        }
        else
        {
            std::cerr << "Falha ao enviar os dados." << std::endl;
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "Erro fatal no sistema: " << e.what() << std::endl;
    }

    return 0;
}