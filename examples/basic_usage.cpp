#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "AnyTrie.hh"

int main() {
    AnyTrie trie(Impl::RadixHashTrie);
    trie.insert("car", {1});
    trie.insert("cart", {2});
    trie.insert("cat", {3});

    std::cout << "exists(cart): " << std::boolalpha << trie.exists("cart") << '\n';
    std::cout << "value(cart): " << trie.get("cart").front() << '\n';

    std::vector<std::string> matches = trie.collectKeysWithPrefix("ca", 10);
    std::sort(matches.begin(), matches.end());
    std::cout << "autocomplete(ca):";
    for (const std::string& match : matches) {
        std::cout << ' ' << match;
    }
    std::cout << '\n';
}
