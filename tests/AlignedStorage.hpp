#pragma once
#include <cstddef>
#include <cstdlib>
#ifdef _WIN32
#include <malloc.h>
#endif

namespace test_storage {
inline void *allocate(std::size_t bytes, std::size_t alignment) noexcept {
#ifdef _WIN32
    return _aligned_malloc(bytes, alignment);
#else
    void *memory = nullptr;
    return posix_memalign(&memory, alignment, bytes) == 0 ? memory : nullptr;
#endif
}
inline void release(void *memory) noexcept {
#ifdef _WIN32
    _aligned_free(memory);
#else
    std::free(memory);
#endif
}
} // namespace test_storage
