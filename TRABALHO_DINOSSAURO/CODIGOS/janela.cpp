// TRABALHO DE COMPUTAÇÃO GRÁFICA
// AUTORES:
// FELIPE KUZNIK THOMÉ

// ARQUIVO GERAÇÃO DA JANELA.CPP

#include "janela.h"
#include <iostream>
#include <cmath>
#include <algorithm>

using namespace std;

Janela::Janela(const char* titulo, int largura, int altura) 
    : m_window(nullptr), m_renderer(nullptr), m_largura(largura), m_altura(altura) {
    
    // Inicializa o subsistema de vídeo da SDL3
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        cerr << "Erro ao inicializar a SDL: " << SDL_GetError() << endl;
        return;
    }

    // Cria a janela e o renderizador juntos
    if (!SDL_CreateWindowAndRenderer(titulo, m_largura, m_altura, 0, &m_window, &m_renderer)) {
        cerr << "Erro ao criar janela e renderizador: " << SDL_GetError() << endl;
        SDL_Quit();
        return;
    }
}










Janela::~Janela() {
    // Destrói os recursos na ordem inversa de criação
    if (m_renderer) {
        SDL_DestroyRenderer(m_renderer);
    }
    if (m_window) {
        SDL_DestroyWindow(m_window);
    }
    SDL_Quit();
}







bool Janela::definirIcone(const char* caminhoArquivoBMP) {
    if (!m_window) return false;

    // Carrega a imagem BMP para uma superfície em memória
    SDL_Surface* icone = SDL_LoadBMP(caminhoArquivoBMP);
    if (!icone) {
        cerr << "Erro ao carregar o ícone: " << SDL_GetError() << endl;
        return false;
    }

    // Define o ícone na janela da SDL3
    bool sucesso = SDL_SetWindowIcon(m_window, icone);

    // A superfície não é mais necessária após ser aplicada à janela, libere-a
    SDL_DestroySurface(icone);

    if (!sucesso) {
        cerr << "Erro ao definir o ícone da janela: " << SDL_GetError() << endl;
        return false;
    }

    return true;
}









bool Janela::estaValida() const {
    return m_window != nullptr && m_renderer != nullptr;
}

void Janela::limpar() {
    for (int y = 0; y < m_altura; y++) {

        // Proporção da altura: 0 no topo e 1 na parte inferior
        double t = min(1.0, (double)y / (m_altura * 0.5));

        // Azul escuro no topo
        int rTopo = 30;
        int gTopo = 120;
        int bTopo = 255;

        // Azul claro na parte inferior
        int rBase = 135;
        int gBase = 206;
        int bBase = 250;

        // Interpolação das cores
        int r = rTopo + (rBase - rTopo) * t;
        int g = gTopo + (gBase - gTopo) * t;
        int b = bTopo + (bBase - bTopo) * t;

        SDL_SetRenderDrawColor(m_renderer, r, g, b, 255);

        SDL_RenderLine(m_renderer, 0, y, m_largura, y);
    }

    // =====================================
    // NUVENS
    // =====================================

    SDL_SetRenderDrawBlendMode(m_renderer, SDL_BLENDMODE_BLEND);

    auto desenharElipse = [&](int cx, int cy, int rx, int ry, int alpha) {

        SDL_SetRenderDrawColor(m_renderer, 255, 255, 255, alpha);

        for (int y = -ry; y <= ry; y++) {

            double proporcao = 1.0 -
                (double)(y * y) / (ry * ry);

            if (proporcao < 0.0)
                continue;

            int largura = rx * sqrt(proporcao);

            SDL_RenderLine(
                m_renderer,
                cx - largura,
                cy + y,
                cx + largura,
                cy + y
            );
        }
    };

    auto desenharNuvem = [&](int x, int y, int escala) {

        // Base da nuvem
        desenharElipse(
            x, y,
            55 * escala,
            15 * escala,
            150
        );

        // Partes superiores
        desenharElipse(
            x - 25 * escala,
            y - 10 * escala,
            23 * escala,
            19 * escala,
            165
        );

        desenharElipse(
            x + 5 * escala,
            y - 20 * escala,
            29 * escala,
            25 * escala,
            175
        );

        desenharElipse(
            x + 35 * escala,
            y - 8 * escala,
            24 * escala,
            18 * escala,
            160
        );
    };

    // Nuvens em diferentes posições
    desenharNuvem(m_largura * 0.19, m_altura * 0.30, 1);
    desenharNuvem(m_largura * 0.48, m_altura * 0.16, 1);
    desenharNuvem(m_largura * 0.80, m_altura * 0.25, 1);
    desenharNuvem(m_largura * 0.95, m_altura * 0.42, 1);

    SDL_SetRenderDrawBlendMode(m_renderer, SDL_BLENDMODE_NONE);

}

void Janela::apresentar() {
    // Mostra o que foi renderizado na tela
    SDL_RenderPresent(m_renderer);
}