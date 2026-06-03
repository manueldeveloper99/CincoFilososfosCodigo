#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using namespace std;

// Constantes
const int NUM_FILOSOFOS = 5;

// Array de mutex, cada uno representa un tenedor
mutex tenedores[NUM_FILOSOFOS];
// Mutex para sincronizar la salida por consola (std::cout)
mutex cout_mutex;

void imprimir_estado(int id, const string &accion) {
  lock_guard<mutex> lock(cout_mutex);
  cout << "Filosofo " << id << " " << accion << endl;
}

void filosofo(int id) {
  int tenedor_izquierdo = id;
  int tenedor_derecho = (id + 1) % NUM_FILOSOFOS;

  for (int iteracion = 0; iteracion < 3; ++iteracion) {
    // 1. Pensar
    imprimir_estado(id, "esta PENSANDO.");
    this_thread::sleep_for(chrono::milliseconds(1000 + rand() % 1000));

    imprimir_estado(id, "tiene HAMBRE y busca tenedores.");

    // 2. Tomar tenedores (Solucion Asimetrica para evitar Deadlock)
    // Los filosofos pares toman primero el derecho, luego el izquierdo.
    // Los filosofos impares toman primero el izquierdo, luego el derecho.
    if (id % 2 == 0) {
      tenedores[tenedor_derecho].lock();
      imprimir_estado(id, "tomo el tenedor derecho (" +
                              to_string(tenedor_derecho) + ").");

      tenedores[tenedor_izquierdo].lock();
      imprimir_estado(id, "tomo el tenedor izquierdo (" +
                              to_string(tenedor_izquierdo) + ").");
    } else {
      tenedores[tenedor_izquierdo].lock();
      imprimir_estado(id, "tomo el tenedor izquierdo (" +
                              to_string(tenedor_izquierdo) + ").");

      tenedores[tenedor_derecho].lock();
      imprimir_estado(id, "tomo el tenedor derecho (" +
                              to_string(tenedor_derecho) + ").");
    }

    // 3. Comer
    imprimir_estado(id, "esta COMIENDO.");
    this_thread::sleep_for(chrono::milliseconds(1000 + rand() % 1000));

    // 4. Soltar tenedores
    tenedores[tenedor_izquierdo].unlock();
    tenedores[tenedor_derecho].unlock();
    imprimir_estado(id, "termino de comer y SOLTO los tenedores.");
  }
}

int main() {
  srand(time(nullptr));
  cout << "--- Inicio de la Cena de los Filosofos ---" << endl;

  vector<thread> hilos_filosofos;

  // Crear y lanzar los hilos para cada filosofo
  for (int i = 0; i < NUM_FILOSOFOS; ++i) {
    hilos_filosofos.push_back(thread(filosofo, i));
  }

  // Esperar a que terminen (en este caso es un bucle infinito)
  // Puedes cambiar el while(true) del filosofo por un numero fijo de
  // iteraciones si deseas que termine.
  for (int i = 0; i < NUM_FILOSOFOS; ++i) {
    hilos_filosofos[i].join();
  }
  cout << "\nPresiona ENTER para salir...";
  cin.get();
  return 0;
}
