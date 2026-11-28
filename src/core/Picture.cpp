#include "core/Picture.h"

#include <algorithm>
#include <cstring>

Picture::Picture(int width, int height) {
    if (width <= 0 || height <= 0) return;
    w_ = width;
    h_ = height;
    data_ = new std::uint8_t[byteSize()]();  // zero-filled
}

Picture::Picture(int width, int height, const std::uint8_t* rgba) : Picture(width, height) {
    if (data_ && rgba) std::memcpy(data_, rgba, byteSize());
}

Picture::Picture(const Picture& other) : w_(other.w_), h_(other.h_) {
    if (other.data_) {
        data_ = new std::uint8_t[byteSize()];
        std::memcpy(data_, other.data_, byteSize());
    }
}

Picture& Picture::operator=(const Picture& other) {
    if (this == &other) return *this;
    // Allocate first: if new[] throws, *this is left unchanged.
    std::uint8_t* fresh = nullptr;
    if (other.data_) {
        fresh = new std::uint8_t[other.byteSize()];
        std::memcpy(fresh, other.data_, other.byteSize());
    }
    delete[] data_;
    data_ = fresh;
    w_ = other.w_;
    h_ = other.h_;
    return *this;
}

Picture::Picture(Picture&& other) noexcept : w_(other.w_), h_(other.h_), data_(other.data_) {
    other.w_ = other.h_ = 0;
    other.data_ = nullptr;
}

Picture& Picture::operator=(Picture&& other) noexcept {
    if (this == &other) return *this;
    delete[] data_;
    w_ = other.w_;
    h_ = other.h_;
    data_ = other.data_;
    other.w_ = other.h_ = 0;
    other.data_ = nullptr;
    return *this;
}

Picture::~Picture() { delete[] data_; }

Picture Picture::cropped(int x, int y, int w, int h) const {
    if (!data_) return Picture();
    x = std::clamp(x, 0, w_ - 1);
    y = std::clamp(y, 0, h_ - 1);
    w = std::clamp(w, 1, w_ - x);
    h = std::clamp(h, 1, h_ - y);
    Picture out(w, h);
    for (int row = 0; row < h; ++row)   // one row of pixels at a time
        std::memcpy(out.data_ + static_cast<std::size_t>(row) * static_cast<std::size_t>(w) * 4,
                    data_ + (static_cast<std::size_t>(y + row) * static_cast<std::size_t>(w_) + static_cast<std::size_t>(x)) * 4,
                    static_cast<std::size_t>(w) * 4);
    return out;
}

Picture Picture::croppedToRatio(float ratio, float offset) const {
    if (!data_ || ratio <= 0) return *this;
    float iw = static_cast<float>(w_), ih = static_cast<float>(h_);
    float cw = iw, ch = iw / ratio;
    if (ch > ih) {
        ch = ih;
        cw = ih * ratio;
    }
    float cx = (iw - cw) / 2, cy = (ih - ch) / 2;
    offset = std::clamp(offset, -1.f, 1.f);
    if (iw - cw > 0.5f) cx += offset * (iw - cw) / 2;
    else cy += offset * (ih - ch) / 2;
    return cropped(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(cw), static_cast<int>(ch));
}

std::uint8_t& Picture::at(int x, int y, int channel) {
    x = std::clamp(x, 0, w_ - 1);
    y = std::clamp(y, 0, h_ - 1);
    return data_[(static_cast<std::size_t>(y) * static_cast<std::size_t>(w_) + static_cast<std::size_t>(x)) * 4 +
                 static_cast<std::size_t>(channel & 3)];
}

std::uint8_t Picture::at(int x, int y, int channel) const {
    return const_cast<Picture*>(this)->at(x, y, channel);
}

bool operator==(const Picture& a, const Picture& b) {
    if (a.w_ != b.w_ || a.h_ != b.h_) return false;
    if (!a.data_ || !b.data_) return a.data_ == b.data_;
    return std::memcmp(a.data_, b.data_, a.byteSize()) == 0;
}
