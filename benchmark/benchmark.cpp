#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "AnyTrie.hh"

using Clock = std::chrono::steady_clock;

static std::string key_for(std::size_t value) {
    std::string key = "word";
    key += std::to_string(1000000000ULL + value);
    key += "-branch-";
    key += static_cast<char>('a' + (value % 26));
    return key;
}

static const char* name_of(Impl implementation) {
    switch (implementation) {
        case Impl::BaseTrie: return "BaseTrie";
        case Impl::HashTrie: return "HashTrie";
        case Impl::RadixTrie: return "RadixTrie";
        case Impl::RadixHashTrie: return "RadixHashTrie";
    }
    return "unknown";
}

static double milliseconds(Clock::time_point start, Clock::time_point end) {
    return std::chrono::duration<double, std::milli>(end - start).count();
}

int main(int argc, char** argv) {
    const std::size_t count = argc > 1 ? std::strtoull(argv[1], nullptr, 10) : 20000;
    const std::size_t repeats = argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 5;
    if (count == 0 || repeats == 0) {
        throw std::invalid_argument("count and repeats must be positive");
    }

    const std::vector<Impl> implementations = {
        Impl::BaseTrie, Impl::HashTrie, Impl::RadixTrie, Impl::RadixHashTrie
    };

    std::cout << "implementation,keys,repeats,build_ms,lookup_ms,checksum,nodes\n";
    std::cout << std::fixed << std::setprecision(3);

    for (Impl implementation : implementations) {
        AnyTrie trie(implementation);
        const auto build_start = Clock::now();
        for (std::size_t i = 0; i < count; ++i) {
            trie.insert(key_for(i), {static_cast<int>(i)});
        }
        const auto build_end = Clock::now();

        std::size_t checksum = 0;
        const auto lookup_start = Clock::now();
        for (std::size_t repeat = 0; repeat < repeats; ++repeat) {
            for (std::size_t i = 0; i < count; ++i) {
                checksum += static_cast<std::size_t>(trie.get(key_for(i)).front());
            }
        }
        const auto lookup_end = Clock::now();

        std::cout << name_of(implementation) << ',' << count << ',' << repeats << ','
                  << milliseconds(build_start, build_end) << ','
                  << milliseconds(lookup_start, lookup_end) << ','
                  << checksum << ',' << trie.getNodeCount() << '\n';
    }
}
