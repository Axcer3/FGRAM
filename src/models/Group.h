#pragma once
#include <string>
#include <vector>

#include "models/Entity.h"
using namespace std;
class StudyGroup;
class SocietyMembers;
class SavedCollection;

// Abstract record of groups.dat: a named set of Ids that belongs to one owner. The group
// holds Ids, never copies of accounts or posts (aggregation). Three kinds share the file:
//   StudyGroup      (X6) - member Ids of a private study group, with roles and a board;
//   SocietyMembers  (X5) - member Ids of one Society account, with committee roles;
//   SavedCollection (P8) - post Ids a person bookmarked under a collection name.
class Group : public Entity {
public:
    Group() = default;
    Group(string name, int ownerId);

    virtual string kindName() const = 0;

    const string& name() const { return name_; }
    int ownerId() const { return ownerId_; }
    const vector<int>& ids() const { return ids_; }
    bool contains(int id) const;
    size_t size() const { return ids_.size(); }

    // The manager reaches the concrete kind through these instead of a cast; each derived
    // class answers for itself and the others answer nullptr.
    virtual StudyGroup* asStudyGroup() { return nullptr; }
    virtual SocietyMembers* asSocietyMembers() { return nullptr; }
    virtual SavedCollection* asSavedCollection() { return nullptr; }

    void write(BinaryWriter& out) const final;
    void read(BinaryReader& in) final;

protected:
    bool addId(int id);       // false if already present or not a valid Id
    bool removeId(int id);    // false if not present
    void setName(const string& n) { name_ = n; }
    virtual void writeExtra(BinaryWriter&) const {}
    virtual void readExtra(BinaryReader&) {}

private:
    string name_;
    int ownerId_ = 0;
    vector<int> ids_;
};
