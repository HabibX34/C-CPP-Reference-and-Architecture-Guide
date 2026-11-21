//! SWIFT SYSTEMS REFERENCE | ONE PRODUCER ONE CONSUMER ACQUIRE RELEASE RING
#include <array>
#include <atomic>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <thread>

template<std::size_t Capacity> class SPSCRing {
    static_assert(Capacity >= 2);
    std::array<std::uint32_t, Capacity> slots{};
    alignas(64) std::atomic<std::size_t> writeIndex{0};
    alignas(64) std::atomic<std::size_t> readIndex{0};
public:
    bool push(std::uint32_t value) noexcept {
        const auto current = writeIndex.load(std::memory_order_relaxed);
        const auto next = (current + 1) % Capacity;
        if (next == readIndex.load(std::memory_order_acquire)) return false;
        slots[current] = value;
        writeIndex.store(next, std::memory_order_release);
        return true;
    }
    bool pop(std::uint32_t& value) noexcept {
        const auto current = readIndex.load(std::memory_order_relaxed);
        if (current == writeIndex.load(std::memory_order_acquire)) return false;
        value = slots[current];
        readIndex.store((current + 1) % Capacity, std::memory_order_release);
        return true;
    }
};
int main() {
    SPSCRing<257> ring; constexpr std::uint32_t count = 200'000;
    std::jthread producer([&](std::stop_token stop) {
        for (std::uint32_t i=0; i<count; ++i) while(!ring.push(i)) { if(stop.stop_requested()) return; std::this_thread::yield(); }
    });
    for (std::uint32_t expected=0; expected<count; ++expected) {
        std::uint32_t actual=0;
        while(!ring.pop(actual)) std::this_thread::yield();
        if(actual!=expected) { std::cerr << "ring ordering failure\n"; return 1; }
    }
    producer.join();
    std::uint32_t value=0; assert(!ring.pop(value));
    std::cout << "200000 ordered transfers passed\n";
}
