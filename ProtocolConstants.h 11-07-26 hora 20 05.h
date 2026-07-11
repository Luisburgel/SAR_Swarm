// ============================================================================
// ProtocolConstants.h — Registro de Constantes de Protocolo (ejecutable)
// Proyecto Colibrí — Enjambre SAR
// ----------------------------------------------------------------------------
// Principio: "Ninguna memoria —humana o artificial— es evidencia."
// Este archivo ES el Registro. Toda constante sellada vive aquí y se verifica
// en tiempo de compilación mediante static_assert. Si compila, el Registro
// es consistente. Si no compila, hay divergencia.
//
// Reglas:
//  - Regla Preventiva de Fuentes: solo extracción literal del repositorio.
//  - Doble Verificación: dos vías independientes deben converger antes de sello.
//  - Hash-in-origin: toda entrega incluye SHA-256 en el momento de emisión.
//
// Ciclo de sello vigente: CONFORME PARA SELLO CONDICIONADO (FrameCodec.h,
// Componente3_Seguridad.h) — ver Libro Maestro.
// ============================================================================

#ifndef COLIBRI_PROTOCOL_CONSTANTS_H
#define COLIBRI_PROTOCOL_CONSTANTS_H

#include <cstdint>
#include <cstddef>

namespace colibri {

// ----------------------------------------------------------------------------
// 1. Identidad de protocolo
// ----------------------------------------------------------------------------
// D1 (resuelto): protocolMagic es de 2 bytes. 0xAA (1 byte) fue NO CONFORME.
inline constexpr std::uint16_t PROTOCOL_MAGIC = 0xAA55;
static_assert(sizeof(PROTOCOL_MAGIC) == 2, "PROTOCOL_MAGIC debe ser de 2 bytes");
static_assert(PROTOCOL_MAGIC == 0xAA55, "PROTOCOL_MAGIC sellado = 0xAA55");

// ----------------------------------------------------------------------------
// 2. Estructura de trama (anclajes del ciclo sellado)
// ----------------------------------------------------------------------------
// El struct ColibriHeader se define en FrameCodec.h. Su tamaño sellado es 18.
// FrameCodec.h DEBE contener: static_assert(sizeof(ColibriHeader) == COLIBRI_HEADER_SIZE);
inline constexpr std::size_t COLIBRI_HEADER_SIZE = 18;

// Trama máxima física LoRa y payload derivado.
inline constexpr std::size_t LORA_MAX_FRAME_LEN = 250;
inline constexpr std::size_t MAX_PAYLOAD_LEN    = 232;

// Verificación aritmética del Registro: 250 − 18 = 232.
static_assert(MAX_PAYLOAD_LEN == LORA_MAX_FRAME_LEN - COLIBRI_HEADER_SIZE,
              "MAX_PAYLOAD_LEN debe ser LORA_MAX_FRAME_LEN - COLIBRI_HEADER_SIZE (232)");

// ----------------------------------------------------------------------------
// 3. Seguridad
// ----------------------------------------------------------------------------
// Condición 4 del sello condicionado: registro formal de HEARTBEAT_AUTH_TAG_LEN.
inline constexpr std::size_t HEARTBEAT_AUTH_TAG_LEN = 4;
static_assert(HEARTBEAT_AUTH_TAG_LEN == 4,
              "HEARTBEAT_AUTH_TAG_LEN sellado = 4 (tag HMAC truncado del heartbeat)");

// ----------------------------------------------------------------------------
// 4. CRC-16/CCITT-FALSE — autoverificación en tiempo de compilación
// ----------------------------------------------------------------------------
// Parámetros: poly=0x1021, init=0xFFFF, sin reflexión, xorout=0x0000.
// Vector de referencia: CRC("123456789") == 0x29B1.
inline constexpr std::uint16_t CRC16_POLY  = 0x1021;
inline constexpr std::uint16_t CRC16_INIT  = 0xFFFF;
inline constexpr std::uint16_t CRC16_CHECK = 0x29B1;

constexpr std::uint16_t crc16_ccitt_false(const char* data, std::size_t len) {
    std::uint16_t crc = CRC16_INIT;
    for (std::size_t i = 0; i < len; ++i) {
        crc = static_cast<std::uint16_t>(crc ^ (static_cast<std::uint16_t>(
                  static_cast<unsigned char>(data[i])) << 8));
        for (int b = 0; b < 8; ++b) {
            crc = (crc & 0x8000u)
                ? static_cast<std::uint16_t>((crc << 1) ^ CRC16_POLY)
                : static_cast<std::uint16_t>(crc << 1);
        }
    }
    return crc;
}

// El Registro se niega a compilar si la implementación de referencia
// no produce el valor sellado. Evidencia ejecutable, no prosa.
static_assert(crc16_ccitt_false("123456789", 9) == CRC16_CHECK,
              "CRC-16/CCITT-FALSE de referencia debe producir 0x29B1");

// ----------------------------------------------------------------------------
// 5. Radio LoRa — hallazgo regulatorio (ENACOM, Argentina / UIT Región 2)
// ----------------------------------------------------------------------------
// LORA_FREQ: 433 MHz (SX1278) → DEPRECADO · 915 MHz AU915 (SX1276/RFM95) → PROPUESTO
// ESTADO: pendiente de confirmación formal de ENACOM. NO SELLADO.
// Al confirmarse, promover LORA_FREQ_HZ_PROPOSED a LORA_FREQ_HZ y eliminar
// la constante deprecada.
inline constexpr std::uint32_t LORA_FREQ_HZ_DEPRECATED = 433'000'000; // NO usar
inline constexpr std::uint32_t LORA_FREQ_HZ_PROPOSED   = 915'000'000; // AU915

static_assert(LORA_FREQ_HZ_PROPOSED == 915'000'000,
              "Banda propuesta: 915 MHz AU915 (pendiente ENACOM)");

} // namespace colibri

#endif // COLIBRI_PROTOCOL_CONSTANTS_H
