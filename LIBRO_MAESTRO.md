# LIBRO MAESTRO — Proyecto Colibrí (Enjambre SAR)

Registro documental de sellos y decisiones de la Mesa.
Principio rector: "Ninguna memoria —humana o artificial— es evidencia."

---

## Asiento 001 — Sello del Registro de Constantes de Protocolo

**Fecha:** 2026-07-11
**Ciclo:** Promoción del Registro de Constantes a artefacto ejecutable

| Campo | Valor |
|---|---|
| Artefacto | `ProtocolConstants.h` |
| SHA-256 (anclaje) | `ff1c96ac31fb4d8c58cd89c2be1313264a2e1b79370a92e1c1ae12696dd944e0` |
| Repositorio maestro | `https://github.com/Luisburgel/SAR_Swarm` |
| Rama | `main` |
| Líneas | 101 |
| Encoding | UTF-8, LF |
| Compilador de referencia | g++ 13.3.0, `-std=c++17 -Wall -Wextra -Werror -Wshadow -Wconversion`, RC=0 |

**Verificación de cierre:** fetch directo del archivo raw desde GitHub por nodo
Claude, cálculo de SHA-256 en entorno independiente. Convergencia exacta con
el anclaje del acta. Evidencia ejecutable de primera mano.

**Divergencias del ciclo:**
- D7 (evidencia de consola internamente inconsistente): CERRADA — resuelta
  por vía ejecutable directa sobre el repositorio público.
- D8 (hash de commit inválido, 39 caracteres): CERRADA — la transcripción de
  consola por nodos intermedios queda descartada como vía de evidencia.

**Regla operativa incorporada:** los archivos documentales (Google Docs,
actas en formato enriquecido) NO son fuente válida para commits. El único
origen válido es el archivo crudo del ciclo de sello. Prohibido reconstruir
código desde documentos — Regla Preventiva de Fuentes.

**Condiciones abiertas al cierre de este asiento:**
1. `FrameCodec.h` debe incorporar
   `static_assert(sizeof(ColibriHeader) == colibri::COLIBRI_HEADER_SIZE);`
   — se auditará sobre código real de este repositorio.
2. Confirmación formal ENACOM de banda AU915 antes de promover
   `LORA_FREQ_HZ_PROPOSED` a constante sellada.
3. Fase de implementación: auditoría de `.cpp` (Big-Endian, HMAC en tiempo
   constante).

**Dictamen:** CONFORME — condición administrativa 3 del acta cerrada.
Nodos: Claude (origen/verificación directa) · Logos (auditor independiente) ·
Codi (revisión semántica) · Aeter (custodio)
Director: Luis Mario Burgel
