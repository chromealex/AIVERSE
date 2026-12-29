// A document of rules or of a map for a reader in Fledge (rules_doc.fdg). Only for .cpp files that call such a reader.
#pragma once
#include <stdexcept>
#include "Call.h"
#include "engine/data/Json.h"

namespace nemi::fledge {
class RulesDoc {
public:
    RulesDoc(const Json& root) : RulesDoc({&root}) {}
    // Several documents, one behind the other.
    explicit RulesDoc(std::initializer_list<const Json*> roots) : roots_(roots), log_(Json::accessLog()) {
        for (const Json* root : roots_) rows_.add(*root);
    }
    const Json& at(int64_t row) const {
        if (objects_.empty()) {
            JsonAccessLog* log = Json::accessLog();
            Json::setAccessLog(nullptr);   // finding the places is no reading
            objects_.resize(rows_.rows.size());
            int32_t first = 0;
            for (const Json* root : roots_) place(*root, first);
            Json::setAccessLog(log);
        }
        return *objects_[size_t(row)];
    }
    detail::Items texts() const { return detail::items(std::span(reinterpret_cast<const uint8_t*>(rows_.texts.data()), rows_.texts.size())); }
    detail::Items spots() const { return detail::items(std::span(rows_.rows)); }
    bool hears() const { return log_ != nullptr; }
    // Writes what the reader asks for into the log that is installed.
    struct Tell {
        const RulesDoc* doc;
        template <class Fn> operator Fn() const {
            Fn out{};
            out.fn = [](void* user, int32_t what, int32_t row, fl_str key, fl_str value) { static_cast<const RulesDoc*>(user)->heard(what, row, key, value); };
            out.ctx = const_cast<RulesDoc*>(doc);
            return out;
        }
    };
    Tell tell() const { return {this}; }

    static void done(int32_t failed) {
        if (!failed) return;
        std::string what = nemi_fdg_error();
        if (what.starts_with("number '") || what.starts_with("integer '")) throw JsonError(what);
        throw std::runtime_error(what);
    }

private:
    std::vector<const Json*> roots_;
    JsonRows rows_;
    JsonAccessLog* log_;
    mutable std::vector<const Json*> objects_;   // by their rows, once one is asked for

    void place(const Json& value, int32_t& row) const {
        objects_[size_t(row++)] = &value;
        for (const Json& item : value.items()) place(item, row);
        if (value.isObject())
            for (const auto& [name, item] : value.members()) place(item, ++row);
    }
    void heard(int32_t what, int32_t row, fl_str key, fl_str value) const {
        if (size_t(row) >= rows_.rows.size()) return;   // an object that the reader has made
        const Json* object = &at(row);
        if (what == 0) log_->keys.emplace_back(object, detail::text(key));
        else if (what == 1) log_->iterated.push_back(object);
        else log_->defaults.push_back({object, detail::text(key), detail::text(value)});
    }
};
} // namespace nemi::fledge
