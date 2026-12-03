#ifndef NIVEL_H
#define NIVEL_H

#include <string>

class Nivel {
public:
    virtual ~Nivel() {} // Destructor virtual
    virtual int getMezclas() const = 0; // Método virtual puro
    virtual std::string getNombre() const = 0;
};

// Clase Hija 1 (Herencia)
class NivelFacil : public Nivel {
public:
    int getMezclas() const override { return 15; } // Menos movimientos
    std::string getNombre() const override { return "FACIL"; }
};

// Clase Hija 2 (Herencia)
class NivelDificil : public Nivel {
public:
    int getMezclas() const override { return 80; } // Más movimientos
    std::string getNombre() const override { return "DIFICIL"; }
};

#endif
