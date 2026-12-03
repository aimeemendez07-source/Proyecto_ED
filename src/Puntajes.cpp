#include "Puntajes.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <ctime>
#include <map>
#include <stdexcept>

std::string fechaActual(){
    time_t now = time(0);
    tm* ltm = localtime(&now);
    
     return std::to_string(ltm->tm_mday) + "/" + std::to_string(1 + ltm->tm_mon) + "/" + std::to_string(1900 + ltm->tm_year);
}


void Puntajes::guardar(const std::string& alias, int puntaje){
    std::ofstream archivo("../Puntajes.txt", std::ios::app);
    if(archivo.is_open()){
        archivo << alias << ", " << puntaje << ", " << fechaActual() << "\n";
        archivo.close();
    }
}

std::vector<RegistroPuntaje> Puntajes::mejoresPuntajes(){
    std::vector<RegistroPuntaje> lista;
    std::ifstream archivo("../Puntajes.txt");
    std::string linea;

    std::map<std::string, RegistroPuntaje> acumulados;

    if(archivo.is_open()){
         while(std::getline(archivo, linea)){
            size_t pos1 = linea.find(',');
            size_t pos2 = linea.find(',', pos1 + 1);

            if(pos1 != std::string::npos && pos2 != std::string::npos){
                std::string alias = linea.substr(0, pos1);
                std::string fecha = linea.substr(pos2 + 1);
                int puntaje = 0;
                try {
                    puntaje = std::stoi(linea.substr(pos1 + 1, pos2 - pos1 - 1));
                } catch (const std::invalid_argument&) {
                    continue;  // no es un numero -> se descarta la linea
                } catch (const std::out_of_range&) {
                    continue;  // numero fuera de rango -> se descarta la linea
                }
                if(acumulados.find(alias) != acumulados.end()){
                    acumulados[alias].puntaje += puntaje;
                    acumulados[alias].fecha = fecha; 
                } else {
                    acumulados[alias] = {alias, puntaje, fecha};
                }
            }
        }
        archivo.close();
    }
    for(const auto& par : acumulados){
        lista.push_back(par.second);
    }
    std::sort(lista.begin(), lista.end(), [](const RegistroPuntaje& a, const RegistroPuntaje& b){return a.puntaje > b.puntaje;});
    
    return lista;
}
