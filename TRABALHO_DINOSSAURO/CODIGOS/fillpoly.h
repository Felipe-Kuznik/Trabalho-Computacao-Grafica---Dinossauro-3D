// TRABALHO DE COMPUTAÇÃO GRÁFICA
// AUTORES:
// FELIPE KUZNIK THOMÉ

// ARQUIVO GERAÇÃO DA FILLPOLY.H

#ifndef FILLPOLY_H
#define FILLPOLY_H

#include <SDL3/SDL.h>  // biblioteca para criar a janela em C++
#include <vector>

using namespace std;




struct Pontos {
    float x;
    float y;
};

struct Poligono {
    vector<Pontos> pontos;
    bool fechado = true;
};

// algoritmo Scanline para preencher poligono criado na janela
void preencherPoligono(SDL_Renderer* renderer, const Poligono& poly, SDL_Color cor);

#endif