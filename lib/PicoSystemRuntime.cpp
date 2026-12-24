#include "PicoSystemRuntime.h"
#include "PicoBootConfig.h"

uint8_t picoProAudioRoutingMode = PICO_BOOT_AUDIO_STEREO;
uint8_t picoProScreenRotationMode = PICO_BOOT_SCREEN_NORMAL;
uint8_t picoProEncoderDirectionMode = PICO_BOOT_ENCODER_NORMAL;
uint8_t picoProEncoderStepMode = PICO_BOOT_ENCODER_FULL_STEP;

void PicoProApplySystemSettings(const PicoBootSystemSettings &settings) {
  if (!PicoBootSystemSettingsValid(&settings)) return;
  __atomic_store_n(&picoProAudioRoutingMode, settings.audio_routing, __ATOMIC_RELEASE);
  __atomic_store_n(&picoProScreenRotationMode, settings.screen_rotation, __ATOMIC_RELEASE);
  __atomic_store_n(&picoProEncoderDirectionMode, settings.encoder_direction, __ATOMIC_RELEASE);
  __atomic_store_n(&picoProEncoderStepMode, settings.encoder_step, __ATOMIC_RELEASE);
}
void PicoProSystemSettingsBegin() {
  PicoBootSystemSettings settings{};
  PicoBootLoadSystemSettings(&settings);
  PicoProApplySystemSettings(settings);
}
