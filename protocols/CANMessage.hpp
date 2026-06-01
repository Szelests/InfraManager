#ifndef CAN_MESSAGE_HPP
#define CAN_MESSAGE_HPP

#include <cstdint>
#include <array>
#include <stdexcept>

class CANMessage {
private:
    uint8_t channel;                  // Canal alvo (0 a 3)
    uint8_t dlc;                      // Data Length Code (0 a 8)
    uint32_t can_id;                  // ID ou PGN (até 29 bits)
    std::array<uint8_t, 8> payload;   // Dados reais do CAN (8 bytes)

public:
    // Construtor
    CANMessage(uint8_t ch, uint8_t data_len, uint32_t id, const std::array<uint8_t, 8>& data);

    // Método principal que gera os 13 bytes que viajarão na rede
    std::array<uint8_t, 13> serialize() const;

    // Getters básicos (caso o Packet10Frames precise validar algo)
    uint8_t getChannel() const { return channel; }
    uint8_t getDlc() const { return dlc; }
};

#endif // CAN_MESSAGE_HPP