#include "core/Picture.h"
#include <cstring>
using namespace std;

Picture::Picture(int width, int height) {
    if (width <= 0 || height <= 0) return;
    w_ = width;
    h_ = height;
    data_ = new uint8_t[byteSize()]();
}

Picture::Picture(int width, int height, const uint8_t* rgba) : Picture(width, height) {
    if (data_ && rgba) memcpy(data_, rgba, byteSize());
}

Picture::Picture(const Picture& other) : w_(other.w_), h_(other.h_) {
    if (other.data_) {
        data_ = new uint8_t[byteSize()];
        memcpy(data_, other.data_, byteSize());
    }
}

Picture& Picture::operator=(const Picture& other) {
    if (this == &other) return *this;
    uint8_t* fresh = nullptr;
    if (other.data_) {
        fresh = new uint8_t[other.byteSize()];
        memcpy(fresh, other.data_, other.byteSize());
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

Picture::~Picture() {
    delete[] data_;
}

Picture Picture::cropped(int x, int y, int w, int h) const {
    if (!data_) return Picture();

    // Clamp x, y, w, h to valid range
    if (x < 0) x = 0;
    if (x > w_ - 1) x = w_ - 1;
    if (y < 0) y = 0;
    if (y > h_ - 1) y = h_ - 1;
    if (w < 1) w = 1;
    if (w > w_ - x) w = w_ - x;
    if (h < 1) h = 1;
    if (h > h_ - y) h = h_ - y;

    Picture out(w, h);
    for (int row = 0; row < h; row++) {
        uint8_t* dst = out.data_ + (size_t)row * w * 4;
        uint8_t* src = data_ + ((size_t)(y + row) * w_ + x) * 4;
        memcpy(dst, src, (size_t)w * 4);
    }
    return out;
}

Picture Picture::croppedToRatio(float ratio, float offset) const {
    if (!data_ || ratio <= 0) return *this;

    float iw = (float)w_, ih = (float)h_;
    float cw = iw, ch = iw / ratio;
    if (ch > ih) {
        ch = ih;
        cw = ih * ratio;
    }

    float cx = (iw - cw) / 2;
    float cy = (ih - ch) / 2;

    if (offset < -1) offset = -1;
    if (offset > 1) offset = 1;

    if (iw - cw > 0.5f) cx += offset * (iw - cw) / 2;
    else cy += offset * (ih - ch) / 2;

    return cropped((int)cx, (int)cy, (int)cw, (int)ch);
}

uint8_t& Picture::at(int x, int y, int channel) {
    if (x < 0) x = 0;
    if (x > w_ - 1) x = w_ - 1;
    if (y < 0) y = 0;
    if (y > h_ - 1) y = h_ - 1;
    return data_[(size_t)y * w_ * 4 + (size_t)x * 4 + (size_t)(channel & 3)];
}

uint8_t Picture::at(int x, int y, int channel) const {
    return const_cast<Picture*>(this)->at(x, y, channel);
}

bool operator==(const Picture& a, const Picture& b) {
    if (a.w_ != b.w_ || a.h_ != b.h_) return false;
    if (!a.data_ || !b.data_) return a.data_ == b.data_;
    return memcmp(a.data_, b.data_, a.byteSize()) == 0;
}   