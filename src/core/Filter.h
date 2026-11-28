#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "core/Picture.h"

// An image filter is a functor: call it like a function on a Picture.
//     Blur blur(40);          // strength 40 %
//     blur(picture);          // applies it in place
// Every filter has an adjustable strength in percent. Grayscale and Blur use 0..100;
// Brightness and Contrast use -100..100 (negative = darker / flatter).
class Filter {
public:
    explicit Filter(int strength) : strength_(strength) {}
    virtual ~Filter() = default;

    virtual void operator()(Picture& pic) const = 0;
    virtual std::string name() const = 0;
    virtual char code() const = 0;                      // one letter used in saved specs
    virtual std::unique_ptr<Filter> clone() const = 0;  // deep copy
    virtual int minStrength() const { return 0; }
    virtual int maxStrength() const { return 100; }
    virtual int defaultStrength() const { return 100; }

    int strength() const { return strength_; }
    Filter& setStrength(int s);                         // clamped to the filter's own range

protected:
    // Small pixel helpers shared by every filter (static: they need no object).
    static std::uint8_t clamp8(float v);
    static float lerp(float a, float b, float t);
    float amount() const { return static_cast<float>(strength_) / 100.f; }
    int strength_;
};

