#include <cassert>
#include <cstdio>
#include <initializer_list>
#include "unit.h"

int main() {
    unit_runtime_desc_t desc{};
    desc.target = unit_header.target;
    desc.api = UNIT_API_VERSION;
    desc.samplerate = 48000;
    desc.output_channels = 2;
    assert(unit_init(&desc) == 0);
    float via_knob[80000], via_keys[80000];
    for (int kana = 0; kana < 104; ++kana) {
        unit_set_param_value(0, kana);
        unit_gate_on(127);
        unit_render(nullptr, via_knob, 40000);
        unit_set_param_value(1, 1);
        unit_set_param_value(2, kana / 88);
        unit_note_on(21 + kana % 88, 127);
        unit_note_off(21 + kana % 88);
        unit_render(nullptr, via_keys, 40000);
        float peak = 0;
        for (int i = 0; i < 80000; ++i) {
            assert(via_keys[i] == via_knob[i]);
            assert(via_keys[i] > -0.99f && via_keys[i] < 0.99f);
            const float magnitude = via_keys[i] < 0 ? -via_keys[i] : via_keys[i];
            if (magnitude > peak) peak = magnitude;
        }
        if (!(peak > 0.8f && peak < 0.99f)) std::fprintf(stderr, "kana=%d peak=%f\n", kana, peak);
        assert(peak > 0.8f && peak < 0.99f);
        assert(via_keys[79999] == 0);
    }
    for (int note : {20, 37, 109, 127}) {
        unit_note_on(note, 127);
        unit_render(nullptr, via_keys, 10);
        for (int i = 0; i < 20; ++i) assert(via_keys[i] == 0);
    }
}
