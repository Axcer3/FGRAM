#pragma once
#include <algorithm>

#include "models/Post.h"
using namespace std;
// Up to five swipeable pictures (P3). The post owns its image list and pages through it with operator[].
class CarouselPost : public Post {
public:
    static constexpr size_t kMaxImages = 5;
    static string check(const vector<string>& images);   // 2 to 5 pictures

    CarouselPost() = default;
    CarouselPost(int authorId, const string& caption, const vector<string>& images)
        : Post(authorId, caption), images_(images.begin(), images.begin() + static_cast<long>(min(images.size(), kMaxImages))) {}

    PostKind kind() const override { return PostKind::Carousel; }
    string kindName() const override { return "Carousel"; }
    vector<string> images() const override { return images_; }
    size_t imageCount() const override { return count(); }
    string imageAt(size_t i) const override { return (*this)[i]; }
    string detailLine() const override { return to_string(images_.size()) + " photos"; }
    unique_ptr<Post> clone() const override { return make_unique<CarouselPost>(*this); }
    int typeTag() const override;

    bool addImage(const string& path);  // false once the limit is reached

    size_t count() const { return images_.size(); }
    const string& operator[](size_t i) const { return images_.at(i); }  // throws out_of_range

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    vector<string> images_;
};
