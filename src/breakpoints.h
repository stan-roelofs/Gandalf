#ifndef __GUI_BREAKPOINTS_H
#define __GUI_BREAKPOINTS_H

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>

#include <gandalf/types.h>

namespace gui
{
    class Breakpoints
    {
    public:
        Breakpoints()
        {
            for (auto& word : words_)
                word.store(0, std::memory_order_relaxed);
        }

        bool Contains(gandalf::word address) const
        {
            const auto bit = static_cast<std::uint32_t>(address);
            return (words_[bit / kBitsPerWord].load(std::memory_order_relaxed) & (std::uint64_t{1} << (bit % kBitsPerWord))) != 0;
        }

        bool Toggle(gandalf::word address)
        {
            const auto bit = static_cast<std::uint32_t>(address);
            const auto mask = std::uint64_t{1} << (bit % kBitsPerWord);
            return (words_[bit / kBitsPerWord].fetch_xor(mask, std::memory_order_relaxed) & mask) == 0;
        }

    private:
        static constexpr std::size_t kBitsPerWord = 64;
        std::array<std::atomic<std::uint64_t>, 0x10000 / kBitsPerWord> words_;
    };
}

#endif
