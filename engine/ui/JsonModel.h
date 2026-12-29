// A data model of RmlUi whose values are JSON
#pragma once
#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/DataModelHandle.h>
#include <RmlUi/Core/DataVariable.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include "engine/data/Json.h"

namespace nemi::ui {

inline Json fromVariant(const Rml::Variant& v) {
    switch (v.GetType()) {
    case Rml::Variant::NONE: return Json();
    case Rml::Variant::BOOL: return Json::fromBool(v.Get<bool>());
    case Rml::Variant::BYTE: case Rml::Variant::CHAR: case Rml::Variant::INT: case Rml::Variant::INT64:
    case Rml::Variant::UINT: case Rml::Variant::UINT64: return Json::number(v.Get<int64_t>());
    case Rml::Variant::FLOAT: case Rml::Variant::DOUBLE: {
        const double d = v.Get<double>();
        if (!std::isfinite(d)) return Json();
        if (d == std::floor(d) && std::abs(d) < 1e14) return Json::number(int64_t(d));
        char text[48];
        std::snprintf(text, sizeof text, "%.14g", d);
        return Json::numberText(text);
    }
    default: return Json::string(v.Get<Rml::String>());
    }
}

// Values of the model are JSON; a place in one of them is its address
struct Values final : Rml::VariableDefinition {
    Values() : VariableDefinition(Rml::DataVariableType::Scalar) {}
    bool Get(void* at, Rml::Variant& out) override {
        const Json& j = *static_cast<const Json*>(at);
        if (j.isString()) out = Rml::String(j.str());
        else if (j.type() == Json::Type::Number) out = std::strtod(j.numberLiteral().c_str(), nullptr);
        else if (j.type() == Json::Type::Bool) out = j.boolean();
        else out = Rml::Variant();
        return true;
    }
    bool Set(void* at, const Rml::Variant& value) override { *static_cast<Json*>(at) = fromVariant(value); return true; }
    int Size(void* at) override {
        const Json& j = *static_cast<const Json*>(at);
        return j.isArray() ? int(j.items().size()) : j.isObject() ? 0 : 1;
    }
    Rml::DataVariable Child(void* at, const Rml::DataAddressEntry& entry) override {
        Json& j = *static_cast<Json*>(at);
        Json* child = nullptr;
        if (entry.index < 0) child = j.isObject() ? j.find(entry.name) : nullptr;
        else if (j.isArray() && size_t(entry.index) < j.items().size()) child = &j.itemsMut()[size_t(entry.index)];
        return child && !child->isNull() ? Rml::DataVariable(this, child) : Rml::DataVariable();
    }
};

// Outlives the context
struct JsonModel {
    Rml::DataModelConstructor rml;
    Values values;
    std::map<std::string, Json> kept;   // the addresses of its values stay

    bool open(Rml::Context* context, const char* name) { return bool(rml = context->CreateDataModel(name)); }
    void set(const std::string& key, Json value) {
        if (!rml) return;
        const auto [at, fresh] = kept.insert_or_assign(key, std::move(value));
        if (fresh) rml.BindCustomDataVariable(key, Rml::DataVariable(&values, &at->second));
        else rml.GetModelHandle().DirtyVariable(key);
    }
    // One member of a value
    void set(const std::string& key, const std::string& member, Json value) {
        const auto at = kept.find(key);
        if (at == kept.end() || !at->second.isObject()) return set(key, Json::object().set(member, std::move(value)));
        at->second.set(member, std::move(value));
        rml.GetModelHandle().DirtyVariable(key);
    }
};

} // namespace nemi::ui
