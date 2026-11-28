#include "unit.h"
#include "voice.h"
#include "gains.h"
#include <cmath>

static constexpr int count = sizeof(words) / sizeof(words[0]);
static constexpr int first_note = 21;
static constexpr float output_gain = 2.0196332f;
static int selected = 0;
static int input_mode = 0;
static int key_bank = 0;
static int rise = 0;

static LpcVoice voice;
static int active = -1;
static uint32_t cursor = 0;
static float amplitude = 0;

static void trigger(int kana, uint8_t velocity) {
    if (velocity == 0 || kana < 0 || kana >= count)
        return;
    active = kana;
    cursor = 0;
    voice.start(kana, rise);

    amplitude = output_gain * velocity / (127.0f * 32768.0f);
}

__unit_callback int8_t unit_init(const unit_runtime_desc_t *desc) {
    if (!desc) return k_unit_err_undef;
    if (desc->target != unit_header.target) return k_unit_err_target;
    if (!UNIT_API_IS_COMPAT(desc->api)) return k_unit_err_api_version;
    if (desc->samplerate != 48000) return k_unit_err_samplerate;
    if (desc->output_channels != 2) return k_unit_err_geometry;
    selected = input_mode = 0;
    key_bank = 0;
    rise = 0;
    active = -1;
    return k_unit_err_none;
}

__unit_callback void unit_reset() { active = -1; }
__unit_callback void unit_suspend() { active = -1; }
__unit_callback void unit_all_note_off() { active = -1; }

__unit_callback void unit_render(const float *, float *out, uint32_t frames) {
    for (uint32_t frame = 0; frame < frames; ++frame) {
        float sample = 0;
        if (active >= 0) {
            sample = voice.render() * gains[active] * amplitude * 32768.0f;
            // Preserve gain below the knee and smoothly contain louder peaks.
            const float magnitude = sample < 0 ? -sample : sample;
            if (magnitude > 0.8f) {
                const float excess = magnitude - 0.8f;
                const float limited = 0.8f + excess / (1.0f + excess / 0.19f);
                sample = sample < 0 ? -limited : limited;
            }
            ++cursor;
            if (cursor >= 4u * words[active].samples + 4u) active = -1;
        }
        *out++ = sample;
        *out++ = sample;
    }
}

__unit_callback void unit_set_param_value(uint8_t id, int32_t value) {
    if (id == 0 && value >= 0 && value < count) selected = value;
    if (id == 1 && value >= 0 && value <= 1) input_mode = value;
    if (id == 2 && value >= 0 && value <= 1) key_bank = value;
    if (id == 3 && value >= 0 && value <= 12) rise = value;
}

__unit_callback int32_t unit_get_param_value(uint8_t id) {
    if (id == 0) return selected;
    if (id == 1) return input_mode;
    if (id == 2) return key_bank;
    if (id == 3) return rise;
    return 0;
}

__unit_callback const char *unit_get_param_str_value(uint8_t id, int32_t value) {
    if (id == 0 && value >= 0 && value < count) return names[value];
    if (id == 1 && value >= 0 && value <= 1) return value == 0 ? "KNOB" : "KEYS";
    if (id == 2 && value >= 0 && value <= 1) return value == 0 ? "1" : "2";
    return nullptr;
}

__unit_callback void unit_note_on(uint8_t note, uint8_t velocity) {
    if (input_mode == 0) trigger(selected, velocity);
    else if (note >= first_note && note < first_note + 88)
        trigger(note - first_note + key_bank * 88, velocity);
}

__unit_callback void unit_gate_on(uint8_t velocity) {
    trigger(selected, velocity);
}
