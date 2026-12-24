#ifndef PICOPRO_BOOT_SYSTEM_SETTINGS_H_
#define PICOPRO_BOOT_SYSTEM_SETTINGS_H_
#include <stdint.h>

#define PICO_BOOT_AUDIO_STEREO 0u
#define PICO_BOOT_AUDIO_MONO_X2 1u
#define PICO_BOOT_SCREEN_NORMAL 0u
#define PICO_BOOT_SCREEN_REVERSE 1u
#define PICO_BOOT_ENCODER_NORMAL 0u
#define PICO_BOOT_ENCODER_REVERSE 1u
// Full counts every step: two per quadrature cycle. Half counts half as many:
// one per cycle, for encoders that would otherwise move two steps per click.
#define PICO_BOOT_ENCODER_FULL_STEP 0u
#define PICO_BOOT_ENCODER_HALF_STEP 1u
#define PICO_BOOT_SYSTEM_SETTINGS_MASK 0x000Fu

typedef struct {
  uint8_t audio_routing;
  uint8_t screen_rotation;
  uint8_t encoder_direction;
  uint8_t encoder_step;
} PicoBootSystemSettings;

static inline int PicoBootSystemSettingsValid(const PicoBootSystemSettings *settings) {
  return settings != 0 && settings->audio_routing <= PICO_BOOT_AUDIO_MONO_X2 &&
         settings->screen_rotation <= PICO_BOOT_SCREEN_REVERSE &&
         settings->encoder_direction <= PICO_BOOT_ENCODER_REVERSE &&
         settings->encoder_step <= PICO_BOOT_ENCODER_HALF_STEP;
}

static inline PicoBootSystemSettings PicoBootSystemSettingsFromFlags(uint16_t flags) {
  PicoBootSystemSettings settings = {
      (uint8_t)(flags & 1u), (uint8_t)((flags >> 1) & 1u),
      (uint8_t)((flags >> 2) & 1u), (uint8_t)((flags >> 3) & 1u)};
  return settings;
}

// The caller validates the settings. All unrelated reserved0 bits survive.
static inline uint16_t PicoBootSystemSettingsFlags(uint16_t flags,
                                                  const PicoBootSystemSettings *settings) {
  return (uint16_t)((flags & ~PICO_BOOT_SYSTEM_SETTINGS_MASK) |
                   settings->audio_routing | ((uint16_t)settings->screen_rotation << 1) |
                   ((uint16_t)settings->encoder_direction << 2) |
                   ((uint16_t)settings->encoder_step << 3));
}
#endif
