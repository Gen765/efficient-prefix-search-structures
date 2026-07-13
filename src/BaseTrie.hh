#ifndef BASETRIE_HH_INCLUDED
#define BASETRIE_HH_INCLUDED

#include <string>
#include <map>
#include <vector>
#include <functional>
#include <stdexcept>


using namespace std;

/** @class BaseTrie
    @brief Representa una trie básica con un template T para el value de cada palabra (key).
           Contiene operaciones de insertar, consultar y eliminar palabras de la trie.
*/
template <typename T>
class BaseTrie {
    private:
        // Métricas:
        // - nodeVisits: se incrementa en cada paso de búsqueda para medir el “trabajo”
        //   de una consulta. Se resetea con resetNodeVisits() antes de medir.
        // - nodeCount: cuenta aproximada de nodos asignados (incluye la raíz).
        size_t nodeVisits = 0;
        size_t nodeExists = 0;
        size_t nodeCount = 0;
        /** @brief Nodo de la trie */
        struct Node {
            T value;
            map<char, Node*> childs;
            bool isEndOfWord;
            Node() {
                isEndOfWord = false;
            }
        };

        /** @brief Raiz de la trie */
        Node* root;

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
                    node->childs[c] = new Node();
                    ++nodeCount;
                }
                insertRec(node->childs[c], word, val, index+1);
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
            else return existsRec(node->childs[c], word, index+1);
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
            return getRec(node->childs[c], word, index+1);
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
            setRec(node->childs[c], word, val, index+1);
        }

        /** @brief Función recursiva auxiliar para remove. Se limpian los nodos necesarios
         *         para no desperdiciar memoria de manera que todos los nodos hoja son palabras en la trie.
         */
        bool removeRec(Node* node, const string& word, size_t index) {
            if (index == word.size()) {
                if (not node->isEndOfWord) throw runtime_error("Error en el remove: la palabra "+word+" no está en la trie.");
                node->isEndOfWord = false;
                return node->childs.empty();
            }
            char c = word[index];
            if (node->childs.count(c) == 0) throw runtime_error("Error en el remove: la palabra "+word+" no está en la trie.");
            bool canDeleteChild = removeRec(node->childs[c], word, index+1);
            if (canDeleteChild) {
                delete node->childs[c];
                node->childs.erase(c);
                --nodeCount;
            }
            return not node->isEndOfWord and node->childs.empty();
        }

        /** @brief Función que libera toda la memoria de la trie */
        void deleteRec(Node* node) {
            if (node == nullptr) return;
            for (auto& key_value : node->childs) {
                deleteRec(key_value.second);
            }
            delete node;
        }

        // auxiliar: recopila claves (cur contiene la clave completa hasta este nodo)
        void collectRec(Node* node, string &cur, vector<string> &out, size_t maxK) {
            ++nodeExists;
            if (out.size() >= maxK) return;
            if (node->isEndOfWord) out.push_back(cur);
            for (auto &kv : node->childs) {
                cur.push_back(kv.first);
                collectRec(kv.second, cur, out, maxK);
                cur.pop_back();
                if (out.size() >= maxK) return;
            }
        }

         void dfsLeafDepth(Node* node, int depth,int& numLeaves, int& sumDepths) const {
                if (node == nullptr) {
                    return;
                }

                if (node->isEndOfWord) {
                    numLeaves = numLeaves + 1;
                    sumDepths = sumDepths + depth;
                }

                for (const auto& kv : node->childs) {
                    Node* child = kv.second;
                    dfsLeafDepth(child, depth + 1, numLeaves, sumDepths);
                }
            }

    public:
        // CONSTRUCTORA

        /** @brief Constructora.
            \pre True
            \post Construye una trie vacía.
            \note Cost: O(1)
        */
        BaseTrie() {
            root = new Node();
            nodeCount = 1;
        }

        // DESTRUCTORA
        /** @brief Destructora.
            \pre True
            \post Destruye la trie y libera toda su memoria.
            \note Cost: O(|nodos de la trie|)
        */
        ~BaseTrie() {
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

        /** @brief Elimina un elemento de la trie.
            \pre word existe en la trie.
            \post word es eliminado de la trie.
            \note Coste: O(|word|)
        */
        void remove(const string& word) {
            removeRec(root, word, 0);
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

        // Devuelve hasta maxK claves que comienzan por prefix
        vector<string> collectKeysWithPrefix(const string &prefix, size_t maxK=1000) {
            Node* node = root;
            // descender por el prefix
            for (size_t i = 0; i < prefix.size(); ++i) {
                char c = prefix[i];
                if (node->childs.count(c) == 0) return {};
                node = node->childs.at(c);
                ++nodeExists;
            }
            string cur = prefix;
            vector<string> out;
            collectRec(node, cur, out, maxK);
            return out;
        }

         double averageDepth() const {
            int numLeaves = 0;
            int sumDepths = 0;

            dfsLeafDepth(root, 0, numLeaves, sumDepths);

            if (numLeaves == 0) {
                return 0.0;
            } else {

                return (sumDepths * 1.0) / numLeaves;
            }
        }

    // aproximación simple del tamaño en bytes: sizeof(Node)*nodeCount
    size_t get_Memory() const {
        return nodeCount * sizeof(Node);
    }

        void resetNodeVisits() { nodeVisits = 0; nodeExists = 0;}
        size_t getNodeVisits() const { return nodeVisits; }
        size_t getExistsVisits() const { return nodeExists; }
        size_t getNodeCount() const { return nodeCount; }
};
#endif
