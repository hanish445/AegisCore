#pragma once
#include <cstdint>
#include "miniaudio.h"

class APU {
public:
    APU();
    ~APU();

    // Wird von der MMU aufgerufen, wenn das Spiel Audio-Einstellungen ändert
    void write_register(uint16_t addr, uint8_t data);
    uint8_t read_register(uint16_t addr);

    // Wird in der Main-Loop aufgerufen, um den Ton synchron zur CPU zu halten
    void step(int cycles);

private:
    ma_device device; // Das miniaudio Audio-Gerät (Lautsprecher)
    
    // Die rohen APU-Register (0xFF10 - 0xFF3F)
    uint8_t audio_registers[0x30] = {0};

    // Der Callback, den miniaudio aufruft, wenn es neue Töne braucht
    static void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);
};