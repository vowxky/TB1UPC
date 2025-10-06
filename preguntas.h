#include "util.h"

struct Pregunta { const char* enunciado; const char* respuesta; };

vector<Pregunta> BANCO_NIVEL1 = {
    {"5 + 8 = ?","13"},{"12 - 7 = ?","5"},{"3 x 4 = ?","12"},{"20 / 4 = ?","5"},
    {"15% de 100 = ?","15"},{"2^3 = ?","8"},{"Raiz de 16 = ?","4"},{"10 x 10 = ?","100"},
    {"50 / 2 = ?","25"},{"7 + 6 = ?","13"}
};
vector<Pregunta> BANCO_NIVEL2 = {
    {"3x + 5 = 20, x = ?","5"},{"2x - 8 = 12, x = ?","10"},{"25% de 200 = ?","50"},
    {"5^2 + 3^2 = ?","34"},{"(8 + 2) x 3 = ?","30"},{"Raiz de 81 = ?","9"},
    {"15 x 4 - 10 = ?","50"},{"100 / 5 + 8 = ?","28"},{"4x = 36, x = ?","9"},
    {"18 - 3 x 2 = ?","12"},{"30% de 150 = ?","45"},{"d/dx(x^2) = ?","2x"}
};
vector<Pregunta> BANCO_NIVEL3 = {
    {"Integral de 2x dx = ?","x^2"},{"Sen(90°) = ?","1"},{"Log base 10 de 100 = ?","2"},
    {"5! = ?","120"},{"2^10 = ?","1024"},{"Hipotenusa: catetos 3 y 4 = ?","5"},
    {"15% de 80 + 20 = ?","32"},{"(x+2)^2 expandido = ?","x^2+4x+4"},
    {"Derivada de 3x^3 = ?","9x^2"},{"3x^2 - 12 = 0, x positivo = ?","2"},
    {"Raiz cubica de 27 = ?","3"},{"Pi redondeado a 2 decimales = ?","3.14"}
};

string normalizar(string s) {
    s.erase(remove_if(s.begin(), s.end(), [](unsigned char c) {return isspace(c) != 0;}), s.end());
    int i = 0; while (i < (int)s.size()) { s[i] = (char)tolower((unsigned char)s[i]); i++; }
    return s;
}
bool es_numero(const string& s) { if (s.empty())return false; char* fin = 0; errno = 0; strtod(s.c_str(), &fin); return errno == 0 && fin && *fin == '\0'; }
bool num_igual(const string& a, const string& b) { char* ea = 0; char* eb = 0; double da = strtod(a.c_str(), &ea), db = strtod(b.c_str(), &eb); if (ea && *ea == '\0' && eb && *eb == '\0') return fabs(da - db) < 1e-9; return false; }

class GestorPreguntas {
    int indice;
    vector<int> orden;
    vector<Pregunta>* banco;
public:
    GestorPreguntas() { indice = 0; banco = 0; }
    void fijar_nivel(int nivel) {
        if (nivel == 1) banco = &BANCO_NIVEL1; else if (nivel == 2) banco = &BANCO_NIVEL2; else banco = &BANCO_NIVEL3;
        indice = 0; int n = (int)banco->size(); orden.resize(n);
        int i = 0; while (i < n) { orden[i] = i; i++; }
        mezclar_enteros(orden);
    }
    const Pregunta& actual() const { return (*banco)[orden[indice % (int)banco->size()]]; }
    bool validar(const string& entrada) const {
        string a = normalizar(entrada), b = normalizar(actual().respuesta);
        if (es_numero(a) && es_numero(b)) return num_igual(a, b);
        return a == b;
    }
    void siguiente() { indice = (indice + 1) % (int)banco->size(); }
};
