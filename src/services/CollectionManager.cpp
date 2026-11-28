#include "services/CollectionManager.h"

#include <algorithm>

#include "core/TextUtil.h"
#include "services/Services.h"

void CollectionManager::save() {
    s_.groupRepo().markChanged();
    s_.saveChanged();
}

std::vector<SavedCollection*> CollectionManager::of(int userId) const {
    std::vector<SavedCollection*> out;
    for (const auto& g : s_.groupRepo().items())
        if (SavedCollection* c = g->asSavedCollection())
            if (c->ownerId() == userId) out.push_back(c);
    return out;
}

Result CollectionManager::toggleSave(int userId, int postId, const std::string& collection) {
    if (!s_.posts().find(postId)) return Result::failure("This post is not available.");
    if (isSaved(userId, postId)) {
        std::vector<int> empty;
        for (SavedCollection* c : of(userId))
            if (c->removePost(postId) && c->size() == 0) empty.push_back(c->id());
        for (int id : empty) s_.groupRepo().remove(id);   // an emptied collection disappears
        s_.events().activity(userId, "removed post #" + std::to_string(postId) + " from saved", postId);
        save();
        return Result::success("Removed from saved.");
    }
    std::string name = TextUtil::trim(collection);
    if (name.empty()) name = SavedCollection::kDefaultName;
    SavedCollection* target = nullptr;
    for (SavedCollection* c : of(userId))
        if (TextUtil::lower(c->name()) == TextUtil::lower(name)) target = c;
    if (!target) target = s_.groupRepo().add(std::make_unique<SavedCollection>(userId, name))->asSavedCollection();
    target->addPost(postId);
    s_.events().activity(userId, "saved post #" + std::to_string(postId) + " to " + target->name(), postId);
    save();
    return Result::success("Saved to " + target->name() + ".");
}

bool CollectionManager::isSaved(int userId, int postId) const {
    for (SavedCollection* c : of(userId))
        if (c->hasPost(postId)) return true;
    return false;
}

std::vector<int> CollectionManager::savedPosts(int userId, const std::string& collection) const {
    std::vector<int> out;
    for (SavedCollection* c : of(userId)) {
        if (!collection.empty() && c->name() != collection) continue;
        for (int id : c->postIds())
            if (std::find(out.begin(), out.end(), id) == out.end()) out.push_back(id);
    }
    return out;
}

std::vector<std::string> CollectionManager::collections(int userId) const {
    std::vector<std::string> out;
    for (SavedCollection* c : of(userId)) out.push_back(c->name());
    std::sort(out.begin(), out.end());
    return out;
}

void CollectionManager::removePost(int postId) {
    bool changed = false;
    for (const auto& g : s_.groupRepo().items())
        if (SavedCollection* c = g->asSavedCollection()) changed = c->removePost(postId) || changed;
    if (changed) save();
}
