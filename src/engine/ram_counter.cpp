#include <atomic>
#include <cstdlib>
#include <malloc.h>
#include <new>

// Diagnostic build only. BetterMap links its own static CRT. Keep its normal
// malloc/free layout; ZenGin's class-specific allocators are not intercepted.
namespace {
constinit std::atomic<std::size_t> live_bytes{};
}

std::size_t bettermap_live_bytes() noexcept {
    return live_bytes.load(std::memory_order_relaxed);
}

void* operator new(std::size_t size) {
    for (;;) {
        if (auto* p = std::malloc(size ? size : 1)) {
            live_bytes.fetch_add(_msize(p), std::memory_order_relaxed);
            return p;
        }
        const auto handler = std::get_new_handler();
        if (!handler) throw std::bad_alloc{};
        handler();
    }
}

void operator delete(void* p) noexcept {
    if (!p) return;
    live_bytes.fetch_sub(_msize(p), std::memory_order_relaxed);
    std::free(p);
}

void* operator new[](std::size_t size) { return ::operator new(size); }
void operator delete[](void* p) noexcept { ::operator delete(p); }
void operator delete(void* p, std::size_t) noexcept { ::operator delete(p); }
void operator delete[](void* p, std::size_t) noexcept { ::operator delete(p); }
