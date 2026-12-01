// TRABALHO DE COMPUTAÇÃO GRÁFICA
// AUTORES:
// FELIPE KUZNIK THOMÉ

// ARQUIVO GERAÇÃO DA ILUMINACAO.H

#ifndef ILUMINACAO_H
#define ILUMINACAO_H

#include "rasterizar.h"

struct CorRGB {
    int r, g, b;
};

struct Lampada {
    Vetor3 posicao;
    CorRGB intensidadeAmbiente;
    CorRGB intensidadeLuz;
};

CorRGB calcularIluminacao(
    const CorRGB& corOriginal,
    const Vetor3& normal,
    const Vetor3& centroFace,
    const Vetor3& posicaoCamera,
    const Lampada& lampada,
    double ka,
    double kd,
    double ks,
    double n
);

#endif