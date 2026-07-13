#ifndef RADIXTRIE_HH_INCLUDED
#define RADIXTRIE_HH_INCLUDED

#include <string>
#include <map>
#include <vector>
#include <functional>
#include <stdexcept>


using namespace std;

/** @class RadixTrie
    @brief Representa una trie radix con un template T para el value de cada palabra (key).
           Contiene operaciones de insertar y consultar palabras.
*/
template <typename T>
class RadixTrie {
    private:
        size_t nodeVisits = 0;
        size_t nodeExists = 0;
        size_t nodeCount = 0;
        struct Node;
        /** @brief Edge de la trie */
        struct Edge {
            Node* ptr;
            string fullkey;
        };
        /** @brief Nodo de la trie */
        struct Node {
            T value;
            map<char, Edge> childs;
            bool isEndOfWord;
            Node() {
                isEndOfWord = false;
            }
        };

        /** @brief Raiz de la trie */
        Node* root;

        /** @brief Comprueva si cad es un prefijo de word empezando en el indice i y la posición 1.
         *         Es decir, comprueba si cad[1] == word[i+1], cad[2] == word[i+2],
         *         ..., cad[cad.length()] == word[i+cad.length()]
         */
        static bool isPrefix(const string& cad, const string& word, int i) {
            int lc = cad.length();
            int lw = word.length()-i;
            if (lc > lw) return false;
            for (int j = 1; j < lc; ++j) {
                if (cad[j] != word[i+j]) return false;
            }
            return true;
        }

        /** @brief Devuelve el una pair de strings: el primer elemento es
         *         el prefijo común más grande, y el segundo, el resto de s1.
         */
        static pair<string, string> longestPrefixMatch(const string &s1, const string &s2) {
            int minLength = min(s1.length(), s2.length());
            int i = 0;

            while (i < minLength && s1[i] == s2[i]) {
                i++;
            }

            return {s1.substr(0, i), s1.substr(i)};
        }

        /** @brief Función recursiva auxiliar para insert. */
        void insertRec(Node* node, const string& word, const T& val, size_t index) {
            if (index == word.size()) {
                if (node->isEndOfWord) throw runtime_error("Error en el insert: la palabra "+word+" ya está en la trie.");
                node->isEndOfWord = true;
                node->value = val;
            }
            else {
                char c = word[index];
                if (node->childs.count(c) == 0) {
                    Edge newEdge;
                    newEdge.fullkey = word.substr(index);
                    newEdge.ptr = new Node();
                    ++nodeCount;
                    node->childs[c] = newEdge;
                    insertRec(node->childs[c].ptr, word, val, index+newEdge.fullkey.length());
                }
                else {
                    const string& prefix = node->childs.at(c).fullkey;
                    if (isPrefix(prefix, word, index)) {
                        insertRec(node->childs[c].ptr, word, val, index+prefix.length());
                    }
                    else {
                        pair<string, string> ps = longestPrefixMatch(prefix, word.substr(index));
                        Edge newEdge;
                        newEdge.fullkey = ps.first;
                        newEdge.ptr = new Node();
                        ++nodeCount;
                        Edge newEdgeLeftPart;
                        newEdgeLeftPart.fullkey = ps.second;
                        newEdgeLeftPart.ptr = node->childs.at(c).ptr;
                        node->childs[c] = newEdge;
                        node->childs[c].ptr->childs[ps.second[0]] = newEdgeLeftPart;
                        insertRec(node->childs[c].ptr, word, val, index+ps.first.length());
                    }
                }
            }
        }

        /** @brief Función recursiva auxiliar para exists. */
        bool existsRec(Node* node, const string& word, size_t index) {
            ++nodeExists;
            if (index == word.size()) {
                return node->isEndOfWord;
            }
            char c = word[index];
            if (node->childs.count(c) == 0) return false;
            const string& prefix = node->childs.at(c).fullkey;
            if (isPrefix(prefix, word, index)) return existsRec(node->childs.at(c).ptr, word, index+prefix.length());
            return false;
        }

        /** @brief Función recursiva auxiliar para get. */
        const T& getRec(Node* node, const string& word, size_t index) {
            ++nodeVisits;
            if (index  == word.size()) {
                if (not node->isEndOfWord) throw runtime_error("Error en el get: la palabra "+word+" no está en la trie.");
                else return node->value;
            }
            char c = word[index];
            if (node->childs.count(c) == 0) throw runtime_error("Error en el get: la palabra "+word+" no está en la trie.");
            const string& prefix = node->childs.at(c).fullkey;
            if (isPrefix(prefix, word, index)) return getRec(node->childs.at(c).ptr, word, index+prefix.length());
            throw runtime_error("Error en el get: la palabra "+word+" no está en la trie.");
        }

        /** @brief Función recursiva auxiliar para set */
        void setRec(Node* node, const string& word, const T& val, size_t index) {
            if (index  == word.size()) {
                if (not node->isEndOfWord) throw runtime_error("Error en el set: la palabra "+word+" no está en la trie.");
                node->value = val;
                return;
            }
            char c = word[index];
            if (node->childs.count(c) == 0) throw runtime_error("Error en el set: la palabra "+word+" no está en la trie.");
            const string& prefix = node->childs.at(c).fullkey;
            if (isPrefix(prefix, word, index)) return setRec(node->childs.at(c).ptr, word, val, index+prefix.length());
            return throw runtime_error("Error en el set: la palabra "+word+" no está en la trie.");
        }

        /** @brief Función que libera toda la memoria de la trie */
        void deleteRec(Node* node) {
            if (node == nullptr) return;
            for (auto& key_value : node->childs) {
                deleteRec(key_value.second.ptr);
            }
            delete node;
        }

        void collectRecRadix(Node* node, const string &cur, const string &prefix, vector<string> &out, size_t maxK) {
            ++nodeExists;
            if (out.size() >= maxK) return;
            // poda: si cur no es prefijo de 'prefix' cuando cur es más corto, o sus primeros |prefix| chars no coinciden
            if (cur.size() < prefix.size()) {
                if (prefix.substr(0, cur.size()) != cur) return;
            } else {
                if (cur.substr(0, prefix.size()) != prefix) return;
            }
            if (node->isEndOfWord && cur.rfind(prefix, 0) == 0) out.push_back(cur);
            for (const auto &kv : node->childs) {
                const Edge &e = kv.second;
                string next = cur + e.fullkey;
                collectRecRadix(e.ptr, next, prefix, out, maxK);
                if (out.size() >= maxK) return;
            }
        }
        void dfsLeafDepthEdges(Node* node, int depthEdges, int& numLeaves, int& sumDepths) const {

            if (node == nullptr) {
                return;
            }

            if (node->isEndOfWord) {
                numLeaves = numLeaves + 1;
                sumDepths = sumDepths + depthEdges;
            }

            for (const auto& kv : node->childs) {
                const Edge& e = kv.second;     // e.ptr, e.fullkey (la cadena comprimida)
                dfsLeafDepthEdges(e.ptr, depthEdges + 1, numLeaves, sumDepths); // +1 por edge
            }
        }

    public:
        // CONSTRUCTORA

        /** @brief Constructora.
            \pre True
            \post Construye una trie vacía.
            \note Cost: O(1)
        */
        RadixTrie() {
            root = new Node();
            nodeCount = 1;
        }

        // DESTRUCTORA
        /** @brief Destructora.
            \pre True
            \post Destruye la trie y libera toda su memoria.
            \note Cost: O(|nodos de la trie|)
        */
        ~RadixTrie() {
            deleteRec(root);
        }

        // CONSULTORAS

        /** @brief Obtiene el valor de un word
            \pre word existe en la trie.
            \post Devuelve el valor de word en la trie.
            \note Coste: O(|word|)
        */
        const T& get(const string& word) {
            return getRec(root, word, 0);
        }

        /** @brief Consulta si existe un elemento
            \pre True
            \post Si word existe en la trie, devuelve true, en caso contrario
                  devuelve false.
            \note Coste: O(|word|)
        */
        bool exists(const string& word) {
            return existsRec(root, word, 0);
        }

        // MODIFICADORAS

        /** @brief Inserta un elemento en la trie.
            \pre word no existe en la trie
            \post Se han insertado word en la trie con el valor val.
            \note Coste: O(|word|)
        */
        void insert(const string& word, const T& val) {
            insertRec(root, word, val, 0);
        }

        /** @brief Modifica el valor de un elemento en la trie.
            \pre word existe en la trie
            \post El valor de word en la trie pasa a ser val.
            \note Coste: O(|word|)
        */
        void set(const string& word, const T& val) {
            setRec(root, word, val, 0);
        }

        /** @brief Inserta todos los pares <key, value> del vector words en la trie.
            \pre Ninguno de los keys (primer valor de cada pareja del vector words) existe en la trie.
            \post Se han insertado todos los pares <key, value> en la trie.
            \note Coste: O(sum|word|)
        */
        void insertMulti(const vector<pair<string, T> >& words) {
            for (const pair<string, T>& p : words) {
                insertRec(root, p.first, p.second, 0);
            }
        }

        vector<string> collectKeysWithPrefix(const string &prefix, size_t maxK=1000) {
            // 1) Bajada guiada por edges comprimidos
            Node* node = root;
            size_t i = 0;
            string cur;  // camino acumulado (concatenación de edges)

            while (i < prefix.size()) {
                char c = prefix[i];
                auto it = node->childs.find(c);
                if (it == node->childs.end()) return {};           // no hay prefijo
                const Edge& e = it->second;
                const string& edge = e.fullkey;

                size_t j = 0;
                while (j < edge.size() && i < prefix.size() && edge[j] == prefix[i]) {
                    ++j; ++i;
                }
                cur += edge;

                if (i == prefix.size()) {                          // prefijo termina aquí (posible mitad de edge)
                    node = e.ptr;                                  // DFS desde este subárbol
                    break;
                }
                if (j == edge.size()) {                            // consumimos edge completo
                    node = e.ptr;
                } else {                                           // mismatch en mitad de edge
                    return {};
                }
            }

            // 2) DFS solo en el subárbol alcanzado (filtrado por 'cur')
            vector<string> out;
            collectRecRadix(node, cur, cur, out, maxK);
            return out;
        }


        size_t get_Memory() const {
            return nodeCount * sizeof(Node);
        }

        double averageDepth() const {

            int numLeaves = 0;
            int sumDepths = 0;

            dfsLeafDepthEdges(root, 0, numLeaves, sumDepths);

            if (numLeaves == 0) {
                return 0.0;
            } else {
                return (sumDepths * 1.0) / numLeaves;
            }
        }

        void resetNodeVisits() { nodeVisits = 0; nodeExists = 0;}
        size_t getNodeVisits() const { return nodeVisits; }
        size_t getExistsVisits() const { return nodeExists; }
        size_t getNodeCount() const { return nodeCount; }
};
#endif
