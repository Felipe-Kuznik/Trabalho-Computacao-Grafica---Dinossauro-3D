// TRABALHO DE COMPUTAÇÃO GRÁFICA
// AUTORES:
// FELIPE KUZNIK THOMÉ

// ARQUIVO GERAÇÃO DA RASTERIZAR.CPP

#include "rasterizar.h"
#include <cmath>
#include <stdexcept>

using namespace std; 





// produto escalar
double produtoEscalar(const Vetor3& a, const Vetor3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// subtrair dois vetores
Vetor3 subtrair(const Vetor3& a, const Vetor3& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

// multiplicar dois vetores
Vetor3 multiplicar(const Vetor3& a, double valor) {
    return {a.x * valor, a.y * valor, a.z * valor};
}

// produto vetorial
Vetor3 produtoVetorial(const Vetor3& a, const Vetor3& b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

// normalizar um vetor
Vetor3 normalizar(const Vetor3& vetor) {
    const double comprimento = sqrt(produtoEscalar(vetor, vetor));

    if (comprimento == 0.0) {
        throw invalid_argument("Nao e possivel normalizar um vetor nulo.");
    }

    return {
        vetor.x / comprimento,
        vetor.y / comprimento,
        vetor.z / comprimento
    };
}





Rasterizador::Rasterizador(const ParametrosCamera& parametros) : camera(parametros), u{0.0, 0.0, 0.0}, v{0.0, 0.0, 0.0}, n{0.0, 0.0, 0.0} {

    calcularBaseDaCamera();

}



void Rasterizador::calcularBaseDaCamera() {
    // Mesmo sentido adotado no código anterior:
    // n = normalizar(posicaoCamera - VRP).
    n = normalizar(subtrair(camera.posicaoCamera, camera.vrp));

    // v = normalizar(up - projecao de up sobre n).
    const double projecao = produtoEscalar(camera.up, n);
    v = normalizar(subtrair(camera.up, multiplicar(n, projecao)));

    // u = v x n.
    u = normalizar(produtoVetorial(v, n));
}



vector<Vetor3> Rasterizador::projetar(
    const vector<Vetor3>& vertices) const {

    vector<Vetor3> calculados;
    calculados.reserve(vertices.size());

    const double centroX = camera.larguraTela / 2.0;
    const double centroY = camera.alturaTela / 2.0;
    const double escalaX = (camera.larguraTela - 1.0) / 2.0;
    const double escalaY = (camera.alturaTela - 1.0) / 2.0;

    for (const Vetor3& ponto : vertices) {
        // Coordenadas do ponto no sistema da câmera.
        const Vetor3 relativo = subtrair(ponto, camera.vrp);

        const double xCamera = produtoEscalar(relativo, u);
        const double yCamera = produtoEscalar(relativo, v);
        const double zCamera = produtoEscalar(relativo, n);

        // Projeção ortográfica e mapeamento para a tela.
        // Mantém a convenção da planilha/código anterior:
        // X usa largura da janela; Y é invertido; Z vai de near a far.
        const double xNormalizado = xCamera / camera.larguraJanela;
        const double yNormalizado = yCamera / camera.alturaJanela;
        const double zNormalizado =
            (zCamera - camera.nearPlane) /
            (camera.farPlane - camera.nearPlane);

        const double xTela = centroX + xNormalizado * escalaX;
        const double yTela = centroY - yNormalizado * escalaY;

        calculados.push_back({xTela, yTela, zNormalizado + 0.5});
    }

    return calculados;
}