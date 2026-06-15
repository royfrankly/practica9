#include <iostream>
#include <stack>
#include <string>
#include <cctype>

using namespace std;

// Funcion para determinar la precedencia de los operadores
int precedencia(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

// 1. Conversion: Infija -> Postfija (Corregido de la guia)
string infijaAPostfija(string expresion) {
    stack<char> pila;
    string salida = "";

    for (char c : expresion) {
        if (isalnum(c)) { // Operando
            salida += c;
        } 
        else if (c == '(') { // Parentesis izquierdo
            pila.push(c);
        } 
        else if (c == ')') { // Parentesis derecho
            while (!pila.empty() && pila.top() != '(') {
                salida += pila.top();
                pila.pop();
            }
            if (!pila.empty()) pila.pop(); // Quitar '('
        } 
        else { // Operadores
            while (!pila.empty() && precedencia(pila.top()) >= precedencia(c)) {
                salida += pila.top();
                pila.pop();
            }
            pila.push(c);
        }
    }

    while (!pila.empty()) {
        salida += pila.top();
        pila.pop();
    }
    return salida;
}

// 2. Conversion: Postfija -> Infija (Codigo de la guia)
string postfijaAInfija(string postfija) {
    stack<string> pila;

    for (char c : postfija) {
        if (isalnum(c)) {
            pila.push(string(1, c));
        } 
        else {
            if (pila.size() < 2) return "Error: Expresion postfija invalida.";
            string op2 = pila.top(); pila.pop();
            string op1 = pila.top(); pila.pop();
            
            string expr = "(" + op1 + c + op2 + ")";
            pila.push(expr);
        }
    }
    return pila.empty() ? "" : pila.top();
}

// 3. Generacion de Codigo de Tres Direcciones (3AC) desde Infija
void infijaACodigoTresDirecciones(string expresion) {
    // Primero pasamos a postfija para facilitar el manejo de la estructura/árbol semántico
    string postfija = infijaAPostfija(expresion);
    stack<string> pilaOperandos;
    int contadorTemporal = 1;

    cout << "\n--- Codigo de Tres Direcciones generado ---" << endl;

    for (char c : postfija) {
        if (isalnum(c)) {
            // El atributo .lugar del operando es su propio nombre/lexema
            pilaOperandos.push(string(1, c));
        } 
        else {
            if (pilaOperandos.size() < 2) {
                cout << "Error en la expresion." << endl;
                return;
            }
            string op2 = pilaOperandos.top(); pilaOperandos.pop();
            string op1 = pilaOperandos.top(); pilaOperandos.pop();

            // Regla semantica: Crear nuevo temporal (E.lugar = nueva Temp())
            string temporal = "t" + to_string(contadorTemporal++);

            // emit(E.lugar = E1.lugar + T.lugar)
            cout << temporal << " = " << op1 << " " << c << " " << op2 << endl;

            // Guardamos el temporal en la pila para que actúe como operando del siguiente nodo
            pilaOperandos.push(temporal);
        }
    }
    cout << "------------------------------------------" << endl;
}

// Menú interactivo principal
int main() {
    int opcion;
    string expresion;

    do {
        cout << "\n=============================================" << endl;
        cout << "   TRADUCCION ORIENTADA POR SINTAXIS" << endl;
        cout << "=============================================" << endl;
        cout << "1. Convertir de Infija a Postfija" << endl;
        cout << "2. Convertir de Postfija a Infija" << endl;
        cout << "3. Convertir de Infija a Codigo de Tres Direcciones (3AC)" << endl;
        cout << "4. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (opcion >= 1 && opcion <= 3) {
            cout << "Ingrese una expresion(ej: inf: A+B*C post:ABC*+): ";
            cin >> expresion;
        }

        switch (opcion) {
            case 1:
                cout << "Resultado Postfijo: " << infijaAPostfija(expresion) << endl;
                break;
            case 2:
                cout << "Resultado Infijo: " << postfijaAInfija(expresion) << endl;
                break;
            case 3:
                infijaACodigoTresDirecciones(expresion);
                break;
            case 4:
                cout << "Saliendo del programa..." << endl;
                break;
            default:
                cout << "Opcion invalida. Intente de nuevo." << endl;
        }
    } while (opcion != 4);

    return 0;
}