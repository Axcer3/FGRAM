#pragma once

#include <filesystem>
#include <fstream>
#include <functional>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "core/BinaryReader.h"
#include "core/BinaryWriter.h"
#include "core/DataFileError.h"

using namespace std;

enum class RepoStatus { Ok, Missing };

template <class T>
class Repository {
public:
    using Factory = function<unique_ptr<T>(int)>;
    static constexpr int kVersion = 1;

    Repository(string path, Factory factory) : path_(move(path)), factory_(move(factory)) {}

    RepoStatus load() {
        items_.clear();
        changed_ = false;

        ifstream f(path_, ios::binary);
        if (!f) return RepoStatus::Missing;

        char magic[4] = {0, 0, 0, 0};
        f.read(magic, 4);
        if (f.gcount() != 4 || string(magic, 4) != "FTG1") {
            throw DataFileError(path_, "wrong or missing FTG1 header");
        }

        BinaryReader r(f);
        int version = r.readInt();
        int count = r.readInt();
        if (!r.good() || version != kVersion || count < 0) {
            throw DataFileError(path_, "unsupported version or bad record count");
        }

        for (int i = 0; i < count; ++i) {
            int tag = r.readInt();
            int size = r.readInt();
            if (!r.good() || size < 0 || size > 64 * 1024 * 1024) {
                throw DataFileError(path_, "record header is damaged");
            }

            string payload(static_cast<size_t>(size), '\0');
            if (size > 0) f.read(&payload[0], size);
            if (f.gcount() != size) {
                throw DataFileError(path_, "file ends in the middle of a record");
            }

            unique_ptr<T> item = factory_(tag);
            if (!item) continue;

            istringstream ps(payload, ios::binary);
            BinaryReader pr(ps);
            int id = pr.readInt();
            item->setId(id);
            item->read(pr);
            if (!pr.good()) continue;

            if (id + 1 > nextId_) nextId_ = id + 1;
            items_.push_back(move(item));
        }

        return RepoStatus::Ok;
    }

    bool save() {
        error_code ec;
        filesystem::path p(path_);
        if (p.has_parent_path()) {
            filesystem::create_directories(p.parent_path(), ec);
        }

        string tmp = path_ + ".tmp";
        {
            ofstream f(tmp, ios::binary | ios::trunc);
            if (!f) return false;

            f.write("FTG1", 4);
            BinaryWriter w(f);
            w.writeInt(kVersion).writeInt(static_cast<int>(items_.size()));

            for (const auto& item : items_) {
                ostringstream ps(ios::binary);
                BinaryWriter pw(ps);
                pw.writeInt(item->id());
                item->write(pw);

                string payload = ps.str();
                w.writeInt(item->typeTag()).writeInt(static_cast<int>(payload.size()));
                f.write(payload.data(), static_cast<streamsize>(payload.size()));
            }

            if (!f) return false;
        }

        changed_ = false;
        filesystem::rename(tmp, path_, ec);
        if (ec) {
            filesystem::remove(path_, ec);
            filesystem::rename(tmp, path_, ec);
        }
        return !ec;
    }

    T* add(unique_ptr<T> item) {
        if (item->id() == 0) item->setId(nextId_);
        if (item->id() + 1 > nextId_) nextId_ = item->id() + 1;
        items_.push_back(move(item));
        changed_ = true;
        return items_.back().get();
    }

    T* find(int id) const {
        for (const auto& it : items_) {
            if (it->id() == id) return it.get();
        }
        return nullptr;
    }

    unique_ptr<T> take(int id) {
        for (size_t i = 0; i < items_.size(); ++i) {
            if (items_[i]->id() == id) {
                unique_ptr<T> out = move(items_[i]);
                items_.erase(items_.begin() + static_cast<long>(i));
                changed_ = true;
                return out;
            }
        }
        return nullptr;
    }

    bool remove(int id) {
        return take(id) != nullptr;
    }

    void markChanged() { changed_ = true; }
    bool changed() const { return changed_; }
    bool saveIfChanged() { return changed_ ? save() : true; }

    static int nextId() { return nextId_; }
    static void reserveIdsBelow(int id) {
        if (id > nextId_) nextId_ = id;
    }

    template <class Pred>
    int removeIf(Pred pred) {
        size_t before = items_.size();
        for (auto it = items_.begin(); it != items_.end(); ) {
            if (pred(*it)) {
                it = items_.erase(it);
            } else {
                ++it;
            }
        }
        if (items_.size() != before) {
            changed_ = true;
        }
        return static_cast<int>(before - items_.size());
    }

    vector<unique_ptr<T>>& items() { return items_; }
    const vector<unique_ptr<T>>& items() const { return items_; }
    size_t size() const { return items_.size(); }
    const string& path() const { return path_; }

private:
    string path_;
    Factory factory_;
    vector<unique_ptr<T>> items_;
    bool changed_ = false;
    static inline int nextId_ = 1;
};   