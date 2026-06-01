#ifndef PACKET_10_FRAMES_HPP
#define PACKET_10_FRAMES_HPP

#include <array>
#include <vector>
#include <stdexcept>
#include "../../protocols/CANMessage.hpp"

class Packet10Frames
{
private:
    // Nosso "contrato" fixo dita que teremos exatamente 10 frames
    static constexpr size_t MAX_FRAMES = 10;
    static constexpr size_t BYTES_PER_FRAME = 13;
    static constexpr size_t TOTAL_BUFFER_SIZE = MAX_FRAMES * BYTES_PER_FRAME; // 130 bytes

    std::vector<CANMessage> frames;

public:
    // Construtor padrão
    Packet10Frames();

    // Adiciona um frame CAN ao pacote (retorna false se já estiver cheio)
    bool addFrame(const CANMessage &msg);

    // Verifica se o pacote está pronto (tem 10 frames)
    bool isFull() const;

    // Gera o buffer final de 130 bytes para ser enviado via UDP
    // Preenche com zeros os frames vazios caso não tenha atingido os 10
    std::array<uint8_t, TOTAL_BUFFER_SIZE> buildPayload() const;

    // Limpa o pacote para o próximo envio
    void clear();
};

#endif // PACKET_10_FRAMES_HPP