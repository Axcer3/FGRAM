#pragma once
#include <functional>
#include <string>
#include <vector>

// Owns every picture file the program copies in (C2). A picture the person drags onto the
// window or picks is copied once into resources/images/posts and from then on is known only
// by its stored name; posts, stories and messages hold that name, never pixel buffers.
// The store deletes a copied file when nothing uses it any more (integration rule for P5).
// Pixels are loaded into textures by the UI's ImageCache, which owns the GPU copies.
class ImageStore {
public:
    explicit ImageStore(std::string folder);

    const std::string& folder() const { return folder_; }
    std::string importFile(const std::string& sourcePath);        // the stored name, or "" if refused
    bool owns(const std::string& name) const;                     // was this file copied in by the store?
    // Deletes each stored file for which stillUsed(name) is false.
    void removeUnused(const std::vector<std::string>& names, const std::function<bool(const std::string&)>& stillUsed);
    std::vector<std::string> storedFiles() const;                  // full paths of every stored picture
    std::vector<std::string> storedNames() const;                  // just the file names (for backups)

private:
    std::string folder_;
    int counter_ = 0;
};
