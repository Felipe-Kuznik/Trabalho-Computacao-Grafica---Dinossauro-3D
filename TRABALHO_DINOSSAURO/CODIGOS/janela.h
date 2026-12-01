// TRABALHO DE COMPUTAÇÃO GRÁFICA
// AUTORES:
// FELIPE KUZNIK THOMÉ

// ARQUIVO GERAÇÃO DA JANELA.H

#ifndef JANELA_H
#define JANELA_H

#include <SDL3/SDL.h>

class Janela {
private:
    SDL_Window* m_window;
    SDL_Renderer* m_renderer;
    int m_largura;
    int m_altura;

public:
    Janela(const char* titulo, int largura, int altura);
    ~Janela();

    bool estaValida() const;
    void limpar();
    void apresentar();

    // Método para carregar icone 
    bool definirIcone(const char* caminhoArquivoBMP);

    // Métodos para expor o renderizador ou desenhar pontos
    SDL_Renderer* obterRenderer() const { return m_renderer; }
};

#endif