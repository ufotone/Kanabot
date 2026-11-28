#pragma once
#include <cmath>
#include <cstdint>
#include "bank.h"

class LpcVoice {
 public:
    void start(unsigned index, int rise) {
        word_ = index;
        rise_ = rise;
        age_ = phase_ = deemphasis_ = previous_input_ = previous_highpass_ = 0;
        previous_ = current_ = 0;
        subframe_ = 0;
        random_ = 1984;
        for (auto &value : state_) value = 0;
        active_ = true;
    }
    void stop() { active_ = false; previous_ = current_ = 0; }
    float render() {
        if (subframe_ == 0) {
            previous_ = current_;
            current_ = tick();
        }
        const float result = previous_ + (current_ - previous_) * (subframe_ / 4.0f);
        subframe_ = (subframe_ + 1) % 4;
        return result;
    }
 private:
    float tick() {
        const auto &word = words[word_];
        if (!active_) return 0;
        if (age_ >= word.samples) { active_ = false; return 0; }
        const unsigned index = age_ / 120;
        const unsigned next = index + 1 < word.count ? index + 1 : index;
        const float blend = (age_ % 120) / 120.0f;
        const auto &a = word.frames[index];
        const auto &b = word.frames[next];
        float coefficients[16], product = 1;
        for (unsigned j = 0; j < 16; ++j) {
            coefficients[j] = (a.k[j] * (1 - blend) + b.k[j] * blend) / 32767.0f;
            product *= 1 - coefficients[j] * coefficients[j];
        }
        const float rms = a.rms * (1 - blend) + b.rms * blend;
        float excitation;
        if (a.pitch > 0) {
            float pitch = a.pitch / 16.0f;
            if (b.pitch > 0) pitch += (b.pitch - a.pitch) / 16.0f * blend;
            float progress = (age_ / float(word.samples) - .30f) / .45f;
            progress = std::fmin(1.0f, std::fmax(0.0f, progress));
            progress = progress * progress * (3 - 2 * progress);
            pitch *= std::exp2(rise_ * progress / 12.0f);
            phase_ += pitch / 12000.0f;
            excitation = 0;
            if (phase_ >= 1) {
                phase_ -= std::floor(phase_);
                excitation = std::sqrt(12000.0f / pitch);
            }
        } else {
            random_ ^= random_ << 13;
            random_ ^= random_ >> 17;
            random_ ^= random_ << 5;
            excitation = (int32_t(random_ >> 8) - 8388608) * (1.7320508f / 8388608.0f);
        }
        float sample = excitation * rms * std::sqrt(std::fmax(product, 1e-15f));
        for (int j = 15; j >= 0; --j) {
            sample -= coefficients[j] * state_[j];
            if (j < 15) state_[j + 1] = state_[j] + coefficients[j] * sample;
        }
        state_[0] = sample;
        deemphasis_ = sample + .85f * deemphasis_;
        const float highpass = deemphasis_ - previous_input_ + .962f * previous_highpass_;
        previous_input_ = deemphasis_;
        previous_highpass_ = highpass;
        const float attack = std::fmin(1.0f, age_ / 60.0f);
        const float release = std::fmin(1.0f, (word.samples - 1 - age_) / 180.0f);
        ++age_;
        return highpass * attack * release;
    }
    float state_[16] = {};
    float phase_ = 0, deemphasis_ = 0, previous_input_ = 0, previous_highpass_ = 0;
    float previous_ = 0, current_ = 0;
    unsigned word_ = 0, age_ = 0, subframe_ = 0;
    int rise_ = 0;
    uint32_t random_ = 1984;
    bool active_ = false;
};
