#pragma once
#include <string>

#include "models/Group.h"

// P8: posts one person bookmarked, under a collection name ("All" when none was chosen).
// It holds post Ids, never copies of the posts (aggregation), so a deleted post simply
// leaves the collection.
class SavedCollection : public Group {
public:
    static constexpr const char* kDefaultName = "All";

    SavedCollection() = default;
    SavedCollection(int ownerId, const std::string& name);

    int typeTag() const override;
    std::string kindName() const override { return "Saved collection"; }
    SavedCollection* asSavedCollection() override { return this; }

    bool addPost(int postId) { return addId(postId); }
    bool removePost(int postId) { return removeId(postId); }
    bool hasPost(int postId) const { return contains(postId); }
    const std::vector<int>& postIds() const { return ids(); }
};
