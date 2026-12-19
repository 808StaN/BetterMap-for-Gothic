#pragma once

#include <algorithm>
#include <span>
#include <string>

#include "map/treasure_script.hpp"

namespace BETTERMAP_ENGINE_NAMESPACE::map_script {
inline zCPar_Symbol* symbol_at(int index) {
    return parser && index >= 0 && index < parser->symtab.table.GetNumInList() ? parser->GetSymbol(index) : nullptr;
}

inline std::span<const unsigned char> instructions(zCPar_Symbol* symbol) {
    if (!symbol || (symbol->type != zPAR_TYPE_FUNC && symbol->type != zPAR_TYPE_INSTANCE &&
            symbol->type != zPAR_TYPE_PROTOTYPE) ||
            !(symbol->flags & zPAR_FLAG_CONST) || (symbol->flags & (zPAR_FLAG_EXTERNAL | zPAR_FLAG_CLASSVAR))) return {};
    int start = -1;
    symbol->GetStackPos(start, 0);
    const auto& code = parser->stack;
    if (!code.stack || start < 0 || start >= code.stacksize) return {};
    return {code.stack + start, std::size_t((std::min)(code.stacksize - start, 16384))};
}

inline std::string literal_string(int index, unsigned element = 0) {
    auto* symbol = symbol_at(index);
    if (!symbol || symbol->type != zPAR_TYPE_STRING || !(symbol->flags & zPAR_FLAG_CONST) ||
        (symbol->flags & zPAR_FLAG_CLASSVAR) || element >= symbol->ele) return {};
    zSTRING value;
    symbol->GetValue(value, int(element));
    return value.ToChar() ? value.ToChar() : "";
}

inline std::string item_name(int index) {
    auto* item = symbol_at(index);
    if (!item || item->type != zPAR_TYPE_INSTANCE) return {};
    const int field = parser->GetIndex(zSTRING("C_ITEM.NAME"));
    if (field < 0) return {};
    std::string name;
    const auto read_name = [&](auto first, int member, auto last) {
        if (member == field && first.op == minimap::treasure::push_var && last.op == minimap::treasure::assign_string)
            name = literal_string(first.value);
    };
    if (item->parent && item->parent->type == zPAR_TYPE_PROTOTYPE)
        minimap::treasure::inspect(instructions(item->parent), read_name);
    if (!minimap::treasure::inspect(instructions(item), read_name)) return {};
    return name;
}
}
