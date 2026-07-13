#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <cctype>
#include <chrono>
#include <stdexcept>
#include <iomanip>
#include <sstream>

#include "AnyTrie.hh"


using namespace std;

string normalize(string s) {
    for (char &c : s) c = tolower(c);
    const string otherApostrophe = "’";
    size_t pos = 0;
    while ((pos = s.find(otherApostrophe, pos)) != string::npos) {
        s.replace(pos, otherApostrophe.size(), "'");
        pos += 1;
    }
    istringstream iss(s);
    string palabra, out;
    while (iss >> palabra) {
        if (!out.empty()) out += ' ';
        out += palabra;
    }
    return out;
}

string removePunctuationAndNormalize(const string s) {
    string tmp;

    for (char c : s) {
        if (isalnum(c) || isspace(c)) {
            tmp.push_back(c);
        }
    }

    istringstream iss(tmp);
    string palabra, compacta;
    while (iss >> palabra) {
        if (!compacta.empty()) compacta.push_back(' ');
        compacta += palabra;
    }

    return normalize(compacta);
}

string trimCopy(const string s){
    size_t a = 0, b = s.size();
    while (a < b && isspace(s[a])) ++a;
    while (b > a && isspace(s[b-1])) --b;
    return s.substr(a, b-a);
}

bool isWordChar(char c)  {
    return isalnum(c) || c == '\'' || c == '_' || c == '-';
}

vector<string> splitWordsStrict(const string line) {
    vector<string> out;
    string cur;
    for (char c : line) {
        if (isWordChar(c)) {
            cur.push_back(c);
        } else if (!cur.empty()) {
            out.push_back(cur);
            cur.clear();
        }
    }

    if (!cur.empty()) out.push_back(cur);
    return out;
}

string revstr(const string s) {
    string r(s.rbegin(), s.rend());
    return r;
}

struct Options {
    Impl impl = Impl::BaseTrie;
    bool indexSuffixes = false;
};

struct Index {
    Options opt;
    AnyTrie trie;
    AnyTrie revTrie;

    explicit Index(const Options& o)
        : opt(o), trie(o.impl), revTrie(o.impl) {}
};

void addHit(AnyTrie &trie, const string key, int lineNumb) {
    if (!trie.exists(key)) {
        vector<int> vec {lineNumb};
        trie.insert(key,vec);
    }
    else {
        auto v = trie.get(key);
        if (!binary_search(v.begin(), v.end(), lineNumb)) {
            v.push_back(lineNumb);
            sort(v.begin(), v.end());
        }
        trie.set(key, v);
    }
}

bool isTerminalPunct(char c) noexcept {
    return c == '.' || c == '?' || c == '!';
}

void stripTerminal(string& s) {
    s = trimCopy(s);
    while (!s.empty() && isTerminalPunct(s.back())) s.pop_back();
    s = trimCopy(s);
}

void pushSentenceRemovePunctNorm(Index& idx, string& sentence, int startLine) {
    stripTerminal(sentence);
    string norm = removePunctuationAndNormalize(sentence);
    if (!norm.empty()) addHit(idx.trie, norm, startLine);
}

void pushSentenceNorm(Index& idx, const string sentence, int startLine) {
    string tmp = trimCopy(sentence);
    while (!tmp.empty() && isTerminalPunct(tmp.back())) tmp.pop_back();
    string norm = normalize(tmp);
    if (!norm.empty()) addHit(idx.trie, norm, startLine);
}

Index buildIndex(const Options &opt, const string path) {
    Index idx(opt);
    ifstream in(path);
    if (!in) throw runtime_error("No se pudo abrir el fichero: " + path);
    string line;
    int lineNumb = 0;

    string curBuf;
    int curStartLine = 0;

    while (getline(in, line)) {
        ++lineNumb;

        string origTrim = trimCopy(line);

        if (opt.indexSuffixes) {
            // PHRASE
            if (curBuf.empty()) {
                if (!origTrim.empty()) {
                    curBuf = origTrim;
                    curStartLine = lineNumb;
                }
            } else {
                if (!origTrim.empty()) {
                    curBuf.push_back(' ');
                    curBuf += origTrim;
                }
            }
            size_t pos = 0;
            while (true) {
                size_t tpos = curBuf.find_first_of(".?!", pos);
                if (tpos == string::npos) break;

                string sentence = curBuf.substr(0, tpos + 1);
                pushSentenceRemovePunctNorm(idx,sentence,curStartLine);
                if (tpos + 1 < curBuf.size()) {
                    size_t next = tpos + 1;
                    while (next < curBuf.size() && isspace(curBuf[next])) ++next;
                    curBuf.erase(0, next);
                    curStartLine = lineNumb;
                    pos = 0;
                } else {
                    curBuf.clear();
                    curStartLine = 0;
                    break;
                }
            }
            if (origTrim.empty() && !curBuf.empty()) {
                pushSentenceRemovePunctNorm(idx,curBuf,curStartLine);
                curBuf.clear();
                curStartLine = 0;
            }
        } else {
            // WORD
            string s = normalize(line);
            vector<string> vecStr = splitWordsStrict(s);
            for (string w : vecStr) {
                addHit(idx.trie, w, lineNumb);
                addHit(idx.revTrie, revstr(w), lineNumb);
            }
        }
    }

    if (opt.indexSuffixes && !curBuf.empty()) pushSentenceNorm(idx,curBuf,curStartLine);

    return idx;
}

struct Suggestion {
    string key;
    int len;
};

bool sugCmpRequested(const Suggestion &a, const Suggestion &b) {
    if (a.len != b.len) return a.len < b.len;
    return a.key < b.key;
}

vector<int> wordSuffixFind(Index &idx, const string suf) {
    if (suf.empty()) return {};
    string rsuf = revstr(suf);
    auto revKeys = idx.revTrie.collectKeysWithPrefix(rsuf, 10000);
    vector<int> lines;
    unordered_set<int> seen;
    for (auto rk : revKeys) {
        auto v = idx.revTrie.get(rk);
        for (int ln : v) {
            if (seen.insert(ln).second) lines.push_back(ln);
        }
    }
    sort(lines.begin(), lines.end());
    return lines;
}

vector<Suggestion> suggestWord(Index &idx, string qPar, size_t k) {
    string q = normalize(qPar);
    if (q.empty() || k == 0) return {};

    size_t fetch = 50;
    auto keys = idx.trie.collectKeysWithPrefix(q, fetch);

    vector<Suggestion> out;
    for (auto w : keys) out.push_back({ w, (int)w.size()});

    sort(out.begin(), out.end(), sugCmpRequested);

    if (out.size() > k) out.resize(k);
    return out;
}

vector<Suggestion> suggestPhrases(Index &idx, string qPar, size_t k) {
    string q = normalize(trimCopy(qPar));
    if (q.empty() || k == 0) return {};

    size_t fetch = k*3;
    auto keys = idx.trie.collectKeysWithPrefix(q, fetch);

    unordered_set<string> seen;
    vector<Suggestion> out;
    for (auto rawKey : keys) {
        string key = trimCopy(rawKey);
        if (key.empty()) continue;
        string kn = normalize(trimCopy(rawKey));
        if (kn.empty()) continue;
        if (!seen.insert(kn).second) continue;
        out.push_back({ kn, (int)kn.size() });
    }

    sort(out.begin(), out.end(), sugCmpRequested);
    if (out.size() > k) out.resize(k);
    return out;
}

//Muestran la ayuda de comandos para modo palabra
void printHelpWords() {
    cout << "Comandos:\n"
         << "  find <texto>       -> lineas donde aparece (palabra exacta)\n"
         << "  suffix <terminacion> -> lineas con palabras que acaban en <terminacion>\n"
         << "  help | quit\n";
}

//Muestran la ayuda de comandos para modo frases/fragmentos
void printHelpPhrases() {
    cout << "Comandos:\n"
         << "  find <texto>       -> lineas donde aparece el fragmento\n"
         << "  help | quit\n";
}

//Pide la implementación de trie a usar
Impl askImpl() {
    cout << "Elige implementacion de trie:\n"
         << "  1) BaseTrie (map)\n"
         << "  2) HashTrie (unordered_map)\n"
         << "  3) RadixTrie (map, edges comprimidos)\n"
         << "  4) RadixHashTrie (unordered_map, edges comprimidos)\n"
         << "Seleccion: ";
    int x;
    while (!(cin>>x) || x<1 || x>4) {
        cout << "Opcion invalida. Elige 1..4: ";
    }
    return static_cast<Impl>(x);
}

static void printMetrics(Index &idx,
                         const chrono::high_resolution_clock::time_point &tStart,
                         const chrono::high_resolution_clock::time_point &tEnd, int suf, int exists) {
    using namespace chrono;
    AnyTrie* actual = &idx.trie;
    if (suf == 1) {
        actual = &idx.revTrie;
    }
    double ms = duration_cast<duration<double, milli>>(tEnd - tStart).count();
    size_t visited;
    if (exists == 1) {
        visited = actual->getNodeVisits();
    }
    else visited = actual->getExistsVisits();
    size_t nodesInTrie = actual->getNodeCount();
    double avgDepth = actual->averageLeafDepth();
    size_t approxBytes = actual->get_Memory();

    cout << "\n-- METRICS --\n";
    cout << "Tiempo (consulta): " << fixed << setprecision(3) << ms << " ms\n";
    cout << "Nodos visitados (esta consulta): " << visited << "\n";
    cout << "Nodos en la trie (esta instancia): " << nodesInTrie << "\n";
    cout << "Profundidad media de hojas: " << fixed << setprecision(2) << avgDepth << "\n";
    cout << "Memoria aprox (nodos) en bytes: " << approxBytes << "\n";
    cout << "----------------\n";
}


int main() {
    Options opt;
    opt.impl = askImpl();

    cout << "¿Buscar palabras exactas o frases? (p/f) [p]: ";
    string s;
    cin >> s;
    opt.indexSuffixes = (!s.empty() && (s == "f" || s == "F"));

    cout << "Ruta del fichero de texto: ";
    string path;
    cin >> path;

    cerr << "Construyendo indice...\n";
    auto t0 = chrono::high_resolution_clock::now();
    Index idx = buildIndex(opt, path);
    auto t1 = chrono::high_resolution_clock::now();
    cerr << "Hecho en " << chrono::duration_cast<chrono::milliseconds>(t1-t0).count() << "\n";

    if (opt.indexSuffixes) printHelpPhrases();
    else printHelpWords();
    string trash;
    getline(cin, trash);
    string line;
    while (true) {
        cout << "\n> ";
        if (!getline(cin, line)) break;
        if (line == "quit" || line=="exit") break;
        if (line == "help") {
            if (opt.indexSuffixes) printHelpPhrases();
            else printHelpWords();
            continue;
        }
        int exists = -1;
        if (line.rfind("find ", 0) == 0) {
            idx.trie.resetNodeVisits();
            auto queryStart = chrono::high_resolution_clock::now();
            auto queryEnd = chrono::high_resolution_clock::now();

            if (!opt.indexSuffixes) {
                // WORDS
                string q = normalize(line.substr(5));
                if (q.empty()) {
                    cout << "Consulta vacía.\n";
                } else {
                    if (idx.trie.exists(q)) {
                        queryEnd = chrono::high_resolution_clock::now();
                        auto v = idx.trie.get(q);
                        cout << "Aparece en " << v.size() << " linea(s): ";
                        for (size_t i = 0; i < v.size(); ++i){
                            if(i) cout << ", ";
                            cout << v[i];
                        }
                        cout << "\n";
                        exists = 1;
                    } else {
                        exists = 0;
                        cout << "No hay resultados exactos.\n";
                        auto sug = suggestWord(idx, q, 5); //autocompletado
                        queryEnd = chrono::high_resolution_clock::now();
                        if (sug.empty()) cout << "  (Sin sugerencias)\n";
                        else {
                            cout << "Sugerencias (prefijo → longitud palabra):\n";
                            for (auto sg : sug) {
                                cout << "  " << sg.key <<", len=" << sg.len << "\n";
                            }
                        }
                    }
                }
            } else {
                // PHRASES / FRAGMENTS
                string q = line.substr(5);
                stripTerminal(q);

                string qn = removePunctuationAndNormalize(q);

                if (qn.empty()) {
                    cout << "Consulta vacía.\n";
                } else {
                    if (idx.trie.exists(qn)) {
                        queryEnd = chrono::high_resolution_clock::now();
                        auto v = idx.trie.get(qn);
                        cout << "Aparece en " << v.size() << " linea(s): ";
                        for (size_t i = 0; i < v.size(); ++i) {
                            if (i) cout << ", ";
                            cout << v[i];
                        }
                        cout << "\n";
                        exists = 1;
                    } else {
                        exists = 0;
                        cout << "No hay resultados exactos.\n";
                        auto frags = suggestPhrases(idx, q, 5); //autocompletado
                        queryEnd = chrono::high_resolution_clock::now();
                        if (frags.empty()) cout << "  (Sin sugerencias)\n";
                        else {
                            for (auto sug : frags) cout << "  " << sug.key << "\n";
                        }
                    }
                }
            }
            printMetrics(idx, queryStart, queryEnd, 0, exists);

        } else if (!opt.indexSuffixes && line.rfind("suffix ", 0)==0) {
            // SUFFIX (solo modo palabra)
            idx.revTrie.resetNodeVisits();
            auto queryStart = chrono::high_resolution_clock::now();
            auto queryEnd = chrono::high_resolution_clock::now();

            string q = normalize(line.substr(7));
            auto res = wordSuffixFind(idx, q);
            if (!res.empty()) {
                queryEnd = chrono::high_resolution_clock::now();
                cout << "Palabras que terminan en '" << q << "' aparecen en " << res.size() << " linea(s): ";
                for (size_t i = 0; i < res.size(); ++i) {
                    if (i) cout << ", ";
                    cout << res[i];
                }
                cout << "\n";
                exists = 1;
            } else {
                queryEnd = chrono::high_resolution_clock::now();
                exists = 0;
                cout << "No hay palabras que terminen en '" << q << "'\n";
            }
            printMetrics(idx, queryStart, queryEnd, 1, exists);

        } else if (line.empty()) {
            continue;
        } else {
            cout << "Comando no reconocido. Escribe 'help'.\n";
        }

    }
    return 0;
}
