#include "CANMessage.hpp"

CANMessage::CANMessage(uint8_t ch, uint8_t data_len, uint32_t id, const std::array<uint8_t, 8> &data)
{
    // Proteções de entrada para garantir que não sujaremos bits vizinhos
    if (ch > 3)
        throw std::invalid_argument("Canal deve ser entre 0 e 3.");
    if (data_len > 8)
        throw std::invalid_argument("DLC deve ser no maximo 8.");
    if (id > 0x1FFFFFFF)
        throw std::invalid_argument("ID CAN excede 29 bits.");

    this->channel = ch;
    this->dlc = data_len;
    this->can_id = id;
    this->payload = data;
}

std::array<uint8_t, 13> CANMessage::serialize() const
{
    std::array<uint8_t, 13> buffer = {0};

    // ---------------------------------------------------------
    // BYTE 0: Controle
    // Estrutura: [Canal (2 bits)] [Reservado (2 bits)] [DLC (4 bits)]
    // Ex: Canal 1 (01) e DLC 8 (1000) -> 0100 1000 -> 0x48
    // ---------------------------------------------------------
    buffer[0] = (channel << 6) | (dlc & 0x0F);

    // ---------------------------------------------------------
    // BYTES 1 a 4: ID / PGN (29 bits dentro de 32 bits)
    // Conversão para Big-Endian (Network Byte Order)
    // O FPGA recebe o byte mais significativo primeiro
    // ---------------------------------------------------------
    buffer[1] = (can_id >> 24) & 0xFF;
    buffer[2] = (can_id >> 16) & 0xFF;
    buffer[3] = (can_id >> 8) & 0xFF;
    buffer[4] = can_id & 0xFF;

    // ---------------------------------------------------------
    // BYTES 5 a 12: Payload (Dados do CAN)
    // Copia os 8 bytes de dados diretos para o buffer final
    // ---------------------------------------------------------
    for (size_t i = 0; i < 8; ++i)
    {
        buffer[5 + i] = payload[i];
    }

    return buffer;
}