#include "models/CarouselPost.h"

#include "core/TypeTag.h"

int CarouselPost::typeTag() const { return TypeTag::CarouselPost; }

bool CarouselPost::addImage(const std::string& path) {
    if (images_.size() >= kMaxImages) return false;
    images_.push_back(path);
    return true;
}

void CarouselPost::writeExtra(BinaryWriter& out) const { out.writeStrings(images_); }

void CarouselPost::readExtra(BinaryReader& in) {
    images_ = in.readStrings();
    if (images_.size() > kMaxImages) images_.resize(kMaxImages);   // never more than five, even from a damaged file
}

std::string CarouselPost::check(const std::vector<std::string>& images) {
    if (images.size() < 2) return "A carousel needs at least 2 pictures.";
    if (images.size() > kMaxImages) return "A carousel holds at most 5 pictures.";
    return "";
}
