#include "models/SavedCollection.h"

#include "core/TypeTag.h"

SavedCollection::SavedCollection(int ownerId, const std::string& name)
    : Group(name.empty() ? kDefaultName : name, ownerId) {}

int SavedCollection::typeTag() const { return TypeTag::SavedCollection; }
