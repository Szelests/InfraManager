#include "Packet10Frames.hpp"

Packet10Frames::Packet10Frames()
{
    // Reserva espaço para evitar realocações dinâmicas
    frames.reserve(MAX_FRAMES);
}

bool Packet10Frames::addFrame(const CANMessage &msg)
{
    if (frames.size() >= MAX_FRAMES)
    {
        return false; // Pacote cheio
    }
    frames.push_back(msg);
    return true;
}

bool Packet10Frames::isFull() const
{
    return frames.size() == MAX_FRAMES;
}

std::array<uint8_t, Packet10Frames::TOTAL_BUFFER_SIZE> Packet10Frames::buildPayload() const
{
    std::array<uint8_t, TOTAL_BUFFER_SIZE> payload = {0}; // Inicializa tudo com zero

    // Itera sobre as mensagens adicionadas
    for (size_t i = 0; i < frames.size(); ++i)
    {
        // Serializa a mensagem individual (gera os 13 bytes)
        std::array<uint8_t, BYTES_PER_FRAME> serializedMsg = frames[i].serialize();

        // Calcula o offset de onde esses 13 bytes vão entrar no buffer de 130 bytes
        size_t offset = i * BYTES_PER_FRAME;

        // Copia os bytes para o payload final
        for (size_t j = 0; j < BYTES_PER_FRAME; ++j)
        {
            payload[offset + j] = serializedMsg[j];
        }
    }

    // Nota: Se `frames.size()` for menor que 10, o restante do buffer
    // continuará como zeros (comportamento seguro para o FPGA).

    return payload;
}

void Packet10Frames::clear()
{
    frames.clear();
}