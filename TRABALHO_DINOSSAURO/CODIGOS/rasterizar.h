// TRABALHO DE COMPUTAÇÃO GRÁFICA
// AUTORES:
// FELIPE KUZNIK THOMÉ

// ARQUIVO GERAÇÃO DA RASTERIZAR.H

#ifndef RASTERIZAR_H
#define RASTERIZAR_H

#include <vector>

using namespace std; 





struct Vetor3 {
    double x;
    double y;
    double z;
};

struct ParametrosCamera {
    Vetor3 vrp;             // Ponto de referência da câmera
    Vetor3 posicaoCamera;   // Posição usada para definir a direção de visão
    Vetor3 up;              // Vetor vertical de referência

    double larguraJanela;
    double alturaJanela;
    double nearPlane;
    double farPlane;

    double larguraTela;
    double alturaTela;
};

class Rasterizador {
public:
    explicit Rasterizador(const ParametrosCamera& parametros);

    // Recebe qualquer quantidade de vértices e devolve os vértices
    // projetados em coordenadas de tela.
    std::vector<Vetor3> projetar(const std::vector<Vetor3>& vertices) const;

private:
    ParametrosCamera camera;
    Vetor3 u;
    Vetor3 v;
    Vetor3 n;

    void calcularBaseDaCamera();
};

double produtoEscalar(const Vetor3& a, const Vetor3& b);

Vetor3 subtrair(const Vetor3& a, const Vetor3& b);

Vetor3 multiplicar(const Vetor3& v, double valor);

Vetor3 produtoVetorial(const Vetor3& a, const Vetor3& b);

Vetor3 normalizar(const Vetor3& vetor);

#endif
