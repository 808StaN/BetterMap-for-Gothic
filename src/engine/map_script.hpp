#pragma once

#include <algorithm>
#include <span>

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
}
