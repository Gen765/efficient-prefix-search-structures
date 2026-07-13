#include <algorithm>
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "AnyTrie.hh"

using std::runtime_error;
using std::sort;
using std::string;
using std::vector;

static vector<string> sorted(vector<string> values) {
    sort(values.begin(), values.end());
    return values;
}

static void test_shared_api(Impl implementation) {
    AnyTrie trie(implementation);

    assert(!trie.exists("car"));
    trie.insert("car", {1});
    trie.insert("cart", {2, 4});
    trie.insert("cat", {3});
    trie.insert("dog", {5});

    assert(trie.exists("car"));
    assert(trie.exists("cart"));
    assert(!trie.exists("ca"));
    assert(trie.get("cart") == Value({2, 4}));

    trie.set("car", {7});
    assert(trie.get("car") == Value({7}));

    assert(sorted(trie.collectKeysWithPrefix("ca", 10)) ==
           vector<string>({"car", "cart", "cat"}));
    assert(trie.collectKeysWithPrefix("missing", 10).empty());
    assert(trie.collectKeysWithPrefix("ca", 2).size() == 2);

    bool duplicate_rejected = false;
    try {
        trie.insert("car", {9});
    } catch (const runtime_error&) {
        duplicate_rejected = true;
    }
    assert(duplicate_rejected);

    bool missing_get_rejected = false;
    try {
        (void)trie.get("missing");
    } catch (const runtime_error&) {
        missing_get_rejected = true;
    }
    assert(missing_get_rejected);
}

template <typename Trie>
static void test_remove() {
    Trie trie;
    trie.insert("car", 1);
    trie.insert("cart", 2);
    const std::size_t nodes_before_remove = trie.getNodeCount();
    trie.remove("car");
    assert(!trie.exists("car"));
    assert(trie.exists("cart"));
    trie.remove("cart");
    assert(!trie.exists("cart"));
    assert(trie.getNodeCount() < nodes_before_remove);
}

int main() {
    test_shared_api(Impl::BaseTrie);
    test_shared_api(Impl::HashTrie);
    test_shared_api(Impl::RadixTrie);
    test_shared_api(Impl::RadixHashTrie);
    test_remove<BaseTrie<int>>();
    test_remove<HashTrie<int>>();

    std::cout << "All prefix-search tests passed (4 implementations).\n";
}
