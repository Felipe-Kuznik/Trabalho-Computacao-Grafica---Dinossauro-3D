// TRABALHO DE COMPUTAÇÃO GRÁFICA
// AUTORES:
// FELIPE KUZNIK THOMÉ

// ARQUIVO GERAÇÃO DA ILUMINACAO.CPP

#include "iluminacao.h"
#include "rasterizar.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {

int limitarCor(double valor) {
    return static_cast<int>(
        std::clamp(std::round(valor), 0.0, 255.0)
    );
}

}

CorRGB calcularIluminacao(const CorRGB& corOriginal, const Vetor3& normal, const Vetor3& centroFace, const Vetor3& posicaoCamera, const Lampada& lampada, double ka, double kd, double ks, double n) {
    
    Vetor3 N = normalizar(normal);
    Vetor3 L = normalizar(subtrair(lampada.posicao, centroFace));
    Vetor3 V = normalizar(subtrair(posicaoCamera, centroFace));

    double NL = produtoEscalar(N, L);

    double difusa = std::max(0.0, NL);
    double especular = 0.0;

    if (NL > 0.0) {
        Vetor3 R = subtrair(
            multiplicar(N, 2.0 * NL),
            L
        );

        R = normalizar(R);

        double RV = std::max(0.0, produtoEscalar(R, V));

        especular = ks * std::pow(RV, n);
    }

    CorRGB resultado;

    // Canal vermelho
    double intensidadeR =
    (lampada.intensidadeAmbiente.r / 255.0) * ka +
    (lampada.intensidadeLuz.r / 255.0) * kd * difusa;

    resultado.r = limitarCor(
        corOriginal.r * intensidadeR +
        lampada.intensidadeLuz.r * especular
    );

    double intensidadeG =
    (lampada.intensidadeAmbiente.g / 255.0) * ka +
    (lampada.intensidadeLuz.g / 255.0) * kd * difusa;

    resultado.g = limitarCor(
        corOriginal.g * intensidadeG +
        lampada.intensidadeLuz.g * especular
    );

    // Canal azul
    double intensidadeB =
    (lampada.intensidadeAmbiente.b / 255.0) * ka +
    (lampada.intensidadeLuz.b / 255.0) * kd * difusa;

    resultado.b = limitarCor(
        corOriginal.b * intensidadeB +
        lampada.intensidadeLuz.b * especular
    );

    return resultado;
}