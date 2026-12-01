// TRABALHO DE COMPUTAÇÃO GRÁFICA
// AUTORES:
// FELIPE KUZNIK THOMÉ

// ARQUIVO GERAÇÃO DA FILLPOLY.CPP

#include "fillpoly.h"
#include <vector>
#include <list>
#include <algorithm>
#include <cmath>

using namespace std;





// FUNÇÃO PRINCIPAL
void preencherPoligono(SDL_Renderer* renderer, const Poligono& poly, SDL_Color cor) {

    // quantidade de vertices
    if (poly.pontos.size() < 3) return;

    // encontrar o menor e maior Y para delimitar o vetor de listas
    int minY = static_cast<int>(floor(poly.pontos[0].y));
    int maxY = static_cast<int>(ceil(poly.pontos[0].y));

    // avaliar o menor e maior Y
    for (const auto& v : poly.pontos) {
        minY = min(minY, static_cast<int>(floor(v.y)));
        maxY = max(maxY, static_cast<int>(ceil(v.y)));
    }

    // para saber o tamanho do vetor de listas de pontos da aresta
    int altura = maxY - minY + 1;
    if (altura <= 0) return;

    // VETOR DE LISTAS:
    // o indice representa a scanline (y - minY)
    // a lista armazena os valores X interceptados naquela scanline
    vector<list<float>> IntercecoesX(altura);

    // =========================================================================
    //               Processar aresta por aresta (FUNÇÃO PRINCIPAL)
    // =========================================================================

    size_t n = poly.pontos.size();
    for (size_t i = 0; i < n; ++i) {

        Pontos p1 = poly.pontos[i];           // vertice atual
        Pontos p2 = poly.pontos[(i + 1) % n]; // conecta a ultima a primeira aresta (circular)

        // garante p1 como o ponto mais abaixo em Y (p1.y < p2.y)
        if (p1.y > p2.y) swap(p1, p2);

        // ignora arestas horizontais (dy == 0)
        if (p1.y == p2.y) continue;

        // variação de distancia
        float dx = static_cast<float>(p2.x - p1.x);
        float dy = static_cast<float>(p2.y - p1.y);
        
        // coeficiente angular inverso (1/m)
        float inclinacao = dx / dy; 

        int yInicio = static_cast<int>(ceil(p1.y));
        int yFim = static_cast<int>(ceil(p2.y));

        float xAtual = p1.x + (yInicio - p1.y) * inclinacao;

        for (int y = yInicio; y < yFim; y++) {

            int PosicaoDoVetor = y - minY;

            if (PosicaoDoVetor >= 0 && PosicaoDoVetor < altura) {
                IntercecoesX[PosicaoDoVetor].push_back(xAtual);
            }

            xAtual += inclinacao;
        }
    }

    // =========================================================================
    //                                PINTURA
    // =========================================================================

    SDL_SetRenderDrawColor(renderer, cor.r, cor.g, cor.b, cor.a);

    // Percorre cada lista do vetor
    for (int i = 0; i < altura; ++i) {

        auto& xList = IntercecoesX[i];

        if (xList.empty()) continue;

        // ordena a lista de interseções X da esquerda para a direita
        xList.sort();

        int currentY = minY + i;

        // percorre a lista de 2 em 2 para pegar os pares de interseção
        auto it = xList.begin();
        while (it != xList.end()) {

            // captura x1
            float x1 = *it;
            ++it;

            // teste de segurança, se não existir par
            if (it == xList.end()) break;

            // captura x2
            float x2 = *it;
            ++it;

            // o inicio e o final que a scanline sera pintada
            int xStart = static_cast<int>(ceil(x1));   // arredonda para cima
            int xEnd   = static_cast<int>(floor(x2));  // arredonda para baixo

            // pinta por fim toda a scanline
            SDL_RenderLine(renderer, (float)xStart, (float)currentY, (float)xEnd, (float)currentY);
            
        }
    }
}