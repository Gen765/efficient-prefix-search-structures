#ifndef ANYTRIE_HH_INCLUDED
#define ANYTRIE_HH_INCLUDED

#include <vector>
#include <stdexcept>
#include <string>

#include "BaseTrie.hh"
#include "HashTrie.hh"
#include "RadixTrie.hh"
#include "RadixHashTrie.hh"


using namespace std;
typedef vector<int> Value;

enum class Impl { BaseTrie=1, HashTrie=2, RadixTrie=3, RadixHashTrie=4 };

class AnyTrie {
public:

    AnyTrie(Impl impl) {
        imple = impl;
    }

    bool exists(const string k) {
        switch (imple) {
            case Impl::BaseTrie:      return base.exists(k);
            case Impl::HashTrie:      return hash.exists(k);
            case Impl::RadixTrie:     return radix.exists(k);
            case Impl::RadixHashTrie: return rhash.exists(k);
        }
        return false;
    }

    Value get(const string k) {
        switch (imple) {
            case Impl::BaseTrie:      return base.get(k);
            case Impl::HashTrie:      return hash.get(k);
            case Impl::RadixTrie:     return radix.get(k);
            case Impl::RadixHashTrie: return rhash.get(k);
        }
        throw runtime_error("impl desconocida en get()");
    }

    void insert(const string k, const Value &v) {
        switch (imple) {
            case Impl::BaseTrie:      base.insert(k, v);  break;
            case Impl::HashTrie:      hash.insert(k, v);  break;
            case Impl::RadixTrie:     radix.insert(k, v); break;
            case Impl::RadixHashTrie: rhash.insert(k, v); break;
        }
    }

    void set(const string k, const Value &v) {
        switch (imple) {
            case Impl::BaseTrie:      base.set(k, v);  break;
            case Impl::HashTrie:      hash.set(k, v);  break;
            case Impl::RadixTrie:     radix.set(k, v); break;
            case Impl::RadixHashTrie: rhash.set(k, v); break;
        }
    }

    vector<string> collectKeysWithPrefix(const string prefix, size_t maxK=1000) {
        switch (imple) {
            case Impl::BaseTrie:      return base.collectKeysWithPrefix(prefix, maxK);
            case Impl::HashTrie:      return hash.collectKeysWithPrefix(prefix, maxK);
            case Impl::RadixTrie:     return radix.collectKeysWithPrefix(prefix, maxK);
            case Impl::RadixHashTrie: return rhash.collectKeysWithPrefix(prefix, maxK);
        }
        return {};
    }

        /**
     * @brief Pone a cero el contador de visitas de nodos de la trie actual.
     * @pre  — (sin precondiciones)
     * @post Las visitas acumuladas desde la última consulta pasan a 0.
     *       No altera la estructura ni los valores.
     */
    void resetNodeVisits() {
        switch (imple) {
            case Impl::BaseTrie:      base.resetNodeVisits(); break;
            case Impl::HashTrie:      hash.resetNodeVisits(); break;
            case Impl::RadixTrie:     radix.resetNodeVisits(); break;
            case Impl::RadixHashTrie: rhash.resetNodeVisits(); break;
        }
    }

    /**
     * @brief Devuelve el número de nodos visitados por la última consulta.
     * @pre  — (sin precondiciones)
     * @post No modifica el estado. Valor relativo al último resetNodeVisits().
     */
    size_t getNodeVisits() const {
        switch (imple) {
            case Impl::BaseTrie:      return base.getNodeVisits();
            case Impl::HashTrie:      return hash.getNodeVisits();
            case Impl::RadixTrie:     return radix.getNodeVisits();
            case Impl::RadixHashTrie: return rhash.getNodeVisits();
        }
        return 0;
    }

    size_t getExistsVisits() const {
    switch (imple) {
        case Impl::BaseTrie:      return base.getExistsVisits();
        case Impl::HashTrie:      return hash.getExistsVisits();
        case Impl::RadixTrie:     return radix.getExistsVisits();
        case Impl::RadixHashTrie: return rhash.getExistsVisits();
    }
    return 0;
}

    /**
     * @brief Nodos actualmente existentes en la estructura (aprox. tamaño lógico).
     * @pre  — (sin precondiciones)
     * @post No modifica el estado. Incluye raíz y nodos internos.
     */
    size_t getNodeCount() const {
        switch (imple) {
            case Impl::BaseTrie:      return base.getNodeCount();
            case Impl::HashTrie:      return hash.getNodeCount();
            case Impl::RadixTrie:     return radix.getNodeCount();
            case Impl::RadixHashTrie: return rhash.getNodeCount();
        }
        return 0;
    }

    size_t get_Memory() const {
        switch (imple) {
            case Impl::BaseTrie:      return base.get_Memory();
            case Impl::HashTrie:      return hash.get_Memory();
            case Impl::RadixTrie:     return radix.get_Memory();
            case Impl::RadixHashTrie: return rhash.get_Memory();
        }
        return 0;
    }

    double averageLeafDepth() const {
        switch (imple) {
            case Impl::BaseTrie:      return base.averageDepth();
            case Impl::HashTrie:      return hash.averageDepth();
            case Impl::RadixTrie:     return radix.averageDepth();
            case Impl::RadixHashTrie: return rhash.averageDepth();
        }
        return 0.0;
    }


private:
    Impl imple;
    BaseTrie<Value>      base;
    HashTrie<Value>      hash;
    RadixTrie<Value>     radix;
    RadixHashTrie<Value> rhash;
};

#endif
