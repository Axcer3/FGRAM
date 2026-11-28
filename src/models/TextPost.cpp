#include "models/TextPost.h"

#include "core/TypeTag.h"

int TextPost::typeTag() const { return TypeTag::TextPost; }

void TextPost::writeExtra(BinaryWriter& out) const { out.writeInt(backgroundSeed_); }

void TextPost::readExtra(BinaryReader& in) { backgroundSeed_ = in.readInt(); }

std::string TextPost::check(const std::string& text) {
    if (text.empty()) return "Write something first.";
    if (text.size() > kMaxLength) return "A text post is limited to " + std::to_string(kMaxLength) + " characters.";
    return "";
}
