#define MINIAUDIO_IMPLEMENTATION
#include "apu.h"
#include <iostream>
#include <cstring>

// --- Der Audio-Callback (Wird von miniaudio in einem separaten Thread aufgerufen) ---
void APU::data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
    APU* apu = (APU*)pDevice->pUserData;
    float* out = (float*)pOutput;

    // Für Schritt 5.1: Einfach Stille ausgeben (alles mit 0 füllen)
    // In Schritt 5.3 und 5.4 werden wir hier unsere Game-Boy-Schallwellen hineinschreiben!
    memset(out, 0, frameCount * pDevice->playback.channels * sizeof(float));
}

// --- Konstruktor: Audio-Gerät initialisieren ---
APU::APU() {
    ma_device_config config = ma_device_config_init(ma_device_type_playback);
    config.playback.format   = ma_format_f32; // 32-bit Float für Audio
    config.playback.channels = 2;             // Stereo (Links/Rechts)
    config.sampleRate        = 44100;         // CD-Qualität (Standard für Windows)
    config.dataCallback      = data_callback;
    config.pUserData         = this;          // Gibt dem Callback Zugriff auf unsere APU-Klasse

    if (ma_device_init(NULL, &config, &device) != MA_SUCCESS) {
        std::cerr << "[APU] Fehler: Konnte Audio-Gerät nicht initialisieren!" << std::endl;
        return;
    }

    ma_device_start(&device); // Schaltet den Lautsprecher-Kanal ein (aktuell noch lautlos)
    std::cout << "[APU] Miniaudio erfolgreich gestartet (44100Hz, Stereo)" << std::endl;
}

// --- Destruktor ---
APU::~APU() {
    ma_device_uninit(&device);
}

// --- Register Lesen/Schreiben (Platzhalter für Schritt 5.2) ---
void APU::write_register(uint16_t addr, uint8_t data) {
    if (addr >= 0xFF10 && addr <= 0xFF3F) {
        audio_registers[addr - 0xFF10] = data;
    }
}

uint8_t APU::read_register(uint16_t addr) {
    if (addr >= 0xFF10 && addr <= 0xFF3F) {
        return audio_registers[addr - 0xFF10];
    }
    return 0xFF;
}

void APU::step(int cycles) {
    // Hier werden wir später die internen APU-Timer aktualisieren
}