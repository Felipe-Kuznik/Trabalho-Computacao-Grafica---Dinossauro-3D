// TRABALHO DE COMPUTAÇÃO GRÁFICA
// AUTORES:
// FELIPE KUZNIK THOMÉ

// ARQUIVO PRINCIPAL

// BIBLIOTECAS
#include "janela.h"
#include <SDL3/SDL.h>
#include <iostream>
#include <iomanip>
#include <vector>
#include "rasterizar.h"
#include "fillpoly.h"
#include "iluminacao.h"
#include <random>
#include <SDL3_ttf/SDL_ttf.h>

using namespace std;







// -------- STRUCTS DO CÓDIGO ---------- //


// Struct que representa uma face de um poligono
struct Face {
    vector<int> indicesVertices;      // Índices que apontam para o vetor de vértices do objeto
    Vetor3 normalFace;                // Vetor normal da face 
    CorRGB cor;                       // Cor da face
};

// Struct que representa um Objeto 3D completo 
struct Objeto3D {
    vector<Vetor3> vertices;     // Coordenadas do Mundo 
    vector<Face> faces;          // Topologia, como os vertices se unem
    double ka;                   // Coeficiente ambiente
    double kd;                   // Coeficiente difuso
    double ks;                   // Coeficiente especular
    double n;                    // Expoente especular
};

// Struct de lista de esféras para existirem ao mesmo tempo
struct EsferaMovel {
    Objeto3D objeto; // Esfera
    double centroX;  // centro da esféra em X
    double centroY;  // centro da esféra em Y
};

// Struct para trabalhar com texto na tela
struct Texto {
    SDL_Texture* textura = nullptr;
    float largura = 0;
    float altura = 0;
};

// -------------------------------------- //






// ------------------------------------------ OBJETOS POSICIONADOS NO MUNDO -------------------------------------------- //

// ----------------------------------------------------------------------------------------------------------------------
// PERSONAGEM PRINCIPAL REPRESENTADO POR UM CUBO
Objeto3D criarCubo() {

    Objeto3D cubo;

    cubo.ka = 0.4;  // mais escuro em geral
    cubo.kd = 0.7;  // um efeito difuso maior
    cubo.ks = 0.4;  // não tem tanto brilho
    cubo.n = 2.44;  // brilho mais espalhado
    
    // Definição dos 8 vértices do cubo
    cubo.vertices = {
        { 1.5, -1.0,   1.5},  // 0
        {12.0, -1.0,  -9.0},  // 1
        { 1.5, 13.5,   1.5},  // 2
        {12.0, 13.5,  -9.0},  // 3
        {12.0, -1.0,   9.0},  // 4
        {22.5, -1.0,  -1.5},  // 5
        {12.0, 13.5,   9.0},  // 6
        {22.5, 13.5,  -1.5}   // 7
    };

    // Definição das faces com a cor RGB BRANCA
    // Organizado em ordem NÃO VISIVEL -> VISIVEL
    cubo.faces = {

        // 1. Face de Trás 
        { {0, 2, 6, 4}, {0,0,0}, {255, 255, 255} },
        // 2. Face da Base 
        { {0, 1, 5, 4}, {0,0,0}, {255, 255, 255} },
        // 3. Face da Esquerda 
        { {0, 1, 3, 2}, {0,0,0}, {255, 255, 255} },
        // 4. Face da Direita 
        { {4, 5, 7, 6}, {0,0,0}, {255, 255, 255} },
        // 5. Face do Topo 
        { {2, 3, 7, 6}, {0,0,0}, {255, 255, 255} },
        // 6. Face da Frente 
        { {1, 5, 7, 3}, {0,0,0}, {255, 255, 255} }

    };

    return cubo;
}
// ----------------------------------------------------------------------------------------------------------------------












// ----------------------------------------------------------------------------------------------------------------------
// CACTOS QUE SÃO REPRESENTADOS POR UM ESFÉRA SIMPLIFICADA (CACTO QUE SE MOVE)
Objeto3D criarEsfera() {

    Objeto3D esfera;

    esfera.ka = 0.4; // pouco iluminação ambiente
    esfera.kd = 0.6; // iluminação difusa mais ou menos
    esfera.ks = 0.5; // brilho normal
    esfera.n = 2.0;  // brilho mais espalhado

    // Definição dos 42 vértices da esfera simplificada
    esfera.vertices = {

        // Polo Norte
        {260.000,  19.300,   0.000}, // 0
        // Primeiro anel 
        {265.500,  17.825,   0.000}, // 1  
        {263.889,  17.825,   3.889}, // 2 
        {260.000,  17.825,   5.500}, // 3  
        {256.111,  17.825,   3.889}, // 4
        {254.500,  17.825,   0.000}, // 5
        {256.111,  17.825,  -3.889}, // 6
        {260.000,  17.825,  -5.500}, // 7 
        {263.889,  17.825,  -3.889}, // 8
        // Segundo anel 
        {269.526,  13.800,   0.000}, // 9
        {266.736,  13.800,   6.736}, // 10
        {260.000,  13.800,   9.526}, // 11
        {253.264,  13.800,   6.736}, // 12
        {250.474,  13.800,   0.000}, // 13
        {253.264,  13.800,  -6.736}, // 14 
        {260.000,  13.800,  -9.526}, // 15 
        {266.736,  13.800,  -6.736}, // 16
        // Terceiro anel 
        {271.000,   8.300,   0.000}, // 17 
        {267.778,   8.300,   7.778}, // 18 
        {260.000,   8.300,  11.000}, // 19 
        {252.222,   8.300,   7.778}, // 20 
        {249.000,   8.300,   0.000}, // 21 
        {252.222,   8.300,  -7.778}, // 22
        {260.000,   8.300, -11.000}, // 23
        {267.778,   8.300,  -7.778}, // 24
        // Quarto anel 
        {269.526,   2.800,   0.000}, // 25
        {266.736,   2.800,   6.736}, // 26
        {260.000,   2.800,   9.526}, // 27
        {253.264,   2.800,   6.736}, // 28
        {250.474,   2.800,   0.000}, // 29
        {253.264,   2.800,  -6.736}, // 30
        {260.000,   2.800,  -9.526}, // 31
        {266.736,   2.800,  -6.736}, // 32
        // Quinto anel
        {265.500,  -1.225,   0.000}, // 33
        {263.889,  -1.225,   3.889}, // 34
        {260.000,  -1.225,   5.500}, // 35
        {256.111,  -1.225,   3.889}, // 36
        {254.500,  -1.225,   0.000}, // 37
        {256.111,  -1.225,  -3.889}, // 38
        {260.000,  -1.225,  -5.500}, // 39
        {263.889,  -1.225,  -3.889}, // 40
        // Polo Sul
        {260.000,  -2.700,   0.000}  // 41 

    };

    // Definição das faces VERDES 
    // Organizado em ordem NÃO VISIVEL -> VISIVEL 
    esfera.faces = {

        // FUNDO
        { {14, 22, 23, 15}, {0,0,0}, {0,255,0} },
        { {15, 23, 24, 16}, {0,0,0}, {0,255,0} },
        { {22, 30, 31, 23}, {0,0,0}, {0,255,0} },
        { {23, 31, 32, 24}, {0,0,0}, {0,255,0} },
        { {6, 14, 15, 7},   {0,0,0}, {0,255,0} },
        { {7, 15, 16, 8},   {0,0,0}, {0,255,0} },
        { {30, 38, 39, 31}, {0,0,0}, {0,255,0} },
        { {31, 39, 40, 32}, {0,0,0}, {0,255,0} },
        { {13, 21, 22, 14}, {0,0,0}, {0,255,0} },
        { {16, 24, 17, 9},  {0,0,0}, {0,255,0} },
        { {21, 29, 30, 22}, {0,0,0}, {0,255,0} },
        { {24, 32, 25, 17}, {0,0,0}, {0,255,0} }, 

        // TRANSIÇÃO DO FUNDO     
        { {0, 6, 7},        {0,0,0}, {0,255,0} },
        { {0, 7, 8},        {0,0,0}, {0,255,0} },
        { {41, 39, 38},     {0,0,0}, {0,255,0} },
        { {41, 40, 39},     {0,0,0}, {0,255,0} },
        { {5, 13, 14, 6},   {0,0,0}, {0,255,0} },
        { {8, 16, 9, 1},    {0,0,0}, {0,255,0} },
        { {29, 37, 38, 30}, {0,0,0}, {0,255,0} },
        { {32, 40, 33, 25}, {0,0,0}, {0,255,0} },
       
        // REGIÃO CENTRAL
        { {0, 5, 6},        {0,0,0}, {0,255,0} },
        { {0, 8, 1},        {0,0,0}, {0,255,0} },
        { {41, 38, 37},     {0,0,0}, {0,255,0} },
        { {41, 33, 40},     {0,0,0}, {0,255,0} },
        { {0, 4, 5},        {0,0,0}, {0,255,0} },
        { {0, 1, 2},        {0,0,0}, {0,255,0} },
        { {41, 37, 36},     {0,0,0}, {0,255,0} },
        { {41, 34, 33},     {0,0,0}, {0,255,0} },

        // TRANSIÇÃO PARA A FRENTE
        { {4, 12, 13, 5},   {0,0,0}, {0,255,0} },
        { {1, 9, 10, 2},    {0,0,0}, {0,255,0} },
        { {28, 36, 37, 29}, {0,0,0}, {0,255,0} },
        { {25, 33, 34, 26}, {0,0,0}, {0,255,0} },
        { {0, 3, 4},        {0,0,0}, {0,255,0} },
        { {0, 2, 3},        {0,0,0}, {0,255,0} },
        { {41, 36, 35},     {0,0,0}, {0,255,0} },
        { {41, 35, 34},     {0,0,0}, {0,255,0} },

        // FRENTE
        { {12, 20, 21, 13}, {0,0,0}, {0,255,0} },
        { {9, 17, 18, 10},  {0,0,0}, {0,255,0} },
        { {20, 28, 29, 21}, {0,0,0}, {0,255,0} },
        { {17, 25, 26, 18}, {0,0,0}, {0,255,0} },
        { {3, 11, 12, 4},   {0,0,0}, {0,255,0} },
        { {2, 10, 11, 3},   {0,0,0}, {0,255,0} },
        { {27, 35, 36, 28}, {0,0,0}, {0,255,0} },
        { {26, 34, 35, 27}, {0,0,0}, {0,255,0} },
        { {19, 27, 28, 20}, {0,0,0}, {0,255,0} },
        { {11, 19, 20, 12}, {0,0,0}, {0,255,0} },
        { {10, 18, 19, 11}, {0,0,0}, {0,255,0} },
        { {18, 26, 27, 19}, {0,0,0}, {0,255,0} }

    };

    return esfera;
}
// ----------------------------------------------------------------------------------------------------------------------











// ----------------------------------------------------------------------------------------------------------------------
// CACTO REPRESENTADO POR UM CILINDRO E UMA SEMI-ESFERA SIMPLIFICADA (CACTO DE FUNDO)
Objeto3D criarCactoFundo() {

    Objeto3D Cacto;

    Cacto.ka = 0.5; // iluminação ambiente mais ou menos
    Cacto.kd = 0.7; // iluminação difusa maior
    Cacto.ks = 0.4; // brilho menor
    Cacto.n = 2.44; // brilho mais espalhado

    // Definição dos 49 vértices do cilindro e da semi-esfera simplificada
    Cacto.vertices = {

        // Anel inferior
        {-56.5,   15.0,   0.0},   // 0
        {-56.969, 15.0,   5.0},   // 1
        {-58.25,  15.0,   8.660}, // 2
        {-60.0,   15.0,   10.0},  // 3
        {-61.75,  15.0,   8.660}, // 4
        {-63.031, 15.0,   5.0},   // 5
        {-63.5,   15.0,   0.0},   // 6
        {-63.031, 15.0,  -5.0},   // 7
        {-61.75,  15.0,  -8.660}, // 8
        {-60.0,   15.0,  -10.0},  // 9
        {-58.25,  15.0,  -8.660}, // 10
        {-56.969, 15.0,  -5.0},   // 11
        // Anel superior
        {-56.5,   36.0,  0.0},    // 12
        {-56.969, 36.0,  5.0},    // 13
        {-58.25,  36.0,  8.660},  // 14
        {-60.0,   36.0,  10.0},   // 15
        {-61.75,  36.0,  8.660},  // 16
        {-63.031, 36.0,  5.0},    // 17
        {-63.5,   36.0,  0.0},    // 18
        {-63.031, 36.0, -5.0},    // 19
        {-61.75,  36.0, -8.660},  // 20
        {-60.0,   36.0, -10.0},   // 21
        {-58.25,  36.0, -8.660},  // 22
        {-56.969, 36.0, -5.0},    // 23
        // Semiesfera - primeiro anel
        {-56.969, 37.75,  0.0},   // 24
        {-57.375, 37.75,  4.330}, // 25
        {-58.484, 37.75,  7.500}, // 26
        {-60.0,   37.75,  8.660}, // 27
        {-61.516, 37.75,  7.500}, // 28
        {-62.625, 37.75,  4.330}, // 29
        {-63.031, 37.75,  0.0},   // 30
        {-62.625, 37.75, -4.330}, // 31
        {-61.516, 37.75, -7.500}, // 32
        {-60.0,   37.75, -8.660}, // 33
        {-58.484, 37.75, -7.500}, // 34
        {-57.375, 37.75, -4.330}, // 35

        // Semiesfera - segundo anel
        {-58.25,  39.031,  0.0},   // 36
        {-58.484, 39.031,  2.5},   // 37
        {-59.125, 39.031,  4.330}, // 38
        {-60.0,   39.031,  5.0},   // 39
        {-60.875, 39.031,  4.330}, // 40
        {-61.516, 39.031,  2.5},   // 41
        {-61.75,  39.031,  0.0},   // 42
        {-61.516, 39.031, -2.5},   // 43
        {-60.875, 39.031, -4.330}, // 44
        {-60.0,   39.031, -5.0},   // 45
        {-59.125, 39.031, -4.330}, // 46
        {-58.484, 39.031, -2.5},   // 47
        // Polo superior
        {-60.0,   39.5,    0.0}    // 48

    };

    // Definição das faces sem cor  
    // Organizado em ordem NÃO VISIVEL -> VISIVEL 
    Cacto.faces = {

        // TAMPA INFERIOR
        {{0, 2, 1}, {0,0,0}, {0,0,0}},
        {{0, 3, 2}, {0,0,0}, {0,0,0}},
        {{0, 4, 3}, {0,0,0}, {0,0,0}},
        {{0, 5, 4}, {0,0,0}, {0,0,0}},
        {{0, 6, 5}, {0,0,0}, {0,0,0}},
        {{0, 7, 6}, {0,0,0}, {0,0,0}},
        {{0, 8, 7}, {0,0,0}, {0,0,0}},
        {{0, 9, 8}, {0,0,0}, {0,0,0}},
        {{0, 10, 9}, {0,0,0}, {0,0,0}},
        {{0, 11, 10}, {0,0,0}, {0,0,0}},
        // FACES LATERAIS
        {{0, 1, 13, 12}, {0,0,0}, {0,0,0}},
        {{1, 2, 14, 13}, {0,0,0}, {0,0,0}},
        {{2, 3, 15, 14}, {0,0,0}, {0,0,0}},
        {{3, 4, 16, 15}, {0,0,0}, {0,0,0}},
        {{4, 5, 17, 16}, {0,0,0}, {0,0,0}},
        {{5, 6, 18, 17}, {0,0,0}, {0,0,0}},
        {{6, 7, 19, 18}, {0,0,0}, {0,0,0}},
        {{7, 8, 20, 19}, {0,0,0}, {0,0,0}},
        {{8, 9, 21, 20}, {0,0,0}, {0,0,0}},
        {{9, 10, 22, 21}, {0,0,0}, {0,0,0}},
        {{10, 11, 23, 22}, {0,0,0}, {0,0,0}},
        {{11, 0, 12, 23}, {0,0,0}, {0,0,0}},
        // TAMPA SUPERIOR
        {{12, 14, 15}, {0,0,0}, {0,0,0}},
        {{12, 15, 16}, {0,0,0}, {0,0,0}},
        {{12, 16, 17}, {0,0,0}, {0,0,0}},
        {{12, 17, 18}, {0,0,0}, {0,0,0}},
        {{12, 18, 19}, {0,0,0}, {0,0,0}},
        {{12, 19, 20}, {0,0,0}, {0,0,0}},
        {{12, 20, 21}, {0,0,0}, {0,0,0}},
        {{12, 21, 22}, {0,0,0}, {0,0,0}},
        {{12, 22, 23}, {0,0,0}, {0,0,0}},
        // SEMIESFERA - EQUADOR ATÉ PRIMEIRO ANEL
        {{12, 13, 25, 24}, {0,0,0}, {0,0,0}},
        {{13, 14, 26, 25}, {0,0,0}, {0,0,0}},
        {{14, 15, 27, 26}, {0,0,0}, {0,0,0}},
        {{15, 16, 28, 27}, {0,0,0}, {0,0,0}},
        {{16, 17, 29, 28}, {0,0,0}, {0,0,0}},
        {{17, 18, 30, 29}, {0,0,0}, {0,0,0}},
        {{18, 19, 31, 30}, {0,0,0}, {0,0,0}},
        {{19, 20, 32, 31}, {0,0,0}, {0,0,0}},
        {{20, 21, 33, 32}, {0,0,0}, {0,0,0}},
        {{21, 22, 34, 33}, {0,0,0}, {0,0,0}},
        {{22, 23, 35, 34}, {0,0,0}, {0,0,0}},
        {{23, 12, 24, 35}, {0,0,0}, {0,0,0}},
        // PRIMEIRO ANEL ATÉ SEGUNDO ANEL
        {{24, 25, 37, 36}, {0,0,0}, {0,0,0}},
        {{25, 26, 38, 37}, {0,0,0}, {0,0,0}},
        {{26, 27, 39, 38}, {0,0,0}, {0,0,0}},
        {{27, 28, 40, 39}, {0,0,0}, {0,0,0}},
        {{28, 29, 41, 40}, {0,0,0}, {0,0,0}},
        {{29, 30, 42, 41}, {0,0,0}, {0,0,0}},
        {{30, 31, 43, 42}, {0,0,0}, {0,0,0}},
        {{31, 32, 44, 43}, {0,0,0}, {0,0,0}},
        {{32, 33, 45, 44}, {0,0,0}, {0,0,0}},
        {{33, 34, 46, 45}, {0,0,0}, {0,0,0}},
        {{34, 35, 47, 46}, {0,0,0}, {0,0,0}},
        {{35, 24, 36, 47}, {0,0,0}, {0,0,0}},
        // SEGUNDO ANEL ATÉ O POLO
        {{36, 37, 48}, {0,0,0}, {0,0,0}},
        {{37, 38, 48}, {0,0,0}, {0,0,0}},
        {{38, 39, 48}, {0,0,0}, {0,0,0}},
        {{39, 40, 48}, {0,0,0}, {0,0,0}},
        {{40, 41, 48}, {0,0,0}, {0,0,0}},
        {{41, 42, 48}, {0,0,0}, {0,0,0}},
        {{42, 43, 48}, {0,0,0}, {0,0,0}},
        {{43, 44, 48}, {0,0,0}, {0,0,0}},
        {{44, 45, 48}, {0,0,0}, {0,0,0}},
        {{45, 46, 48}, {0,0,0}, {0,0,0}},
        {{46, 47, 48}, {0,0,0}, {0,0,0}},
        {{47, 36, 48}, {0,0,0}, {0,0,0}},
    
    };

    // Atribuição de cor verde estilizada para todas as faces do cacto
    // Listras verticais no cacto
    for (int i = 0; i < 12; i++) {

        CorRGB cor;

        if (i % 2 == 0)
            cor = {15, 65, 20};  // Verde escuro
        else
            cor = {35, 130, 45}; // Verde claro

        // Laterais do cilindro
        Cacto.faces[10 + i].cor = cor;

        // Equador até o primeiro anel
        Cacto.faces[31 + i].cor = cor;

        // Primeiro até o segundo anel
        Cacto.faces[43 + i].cor = cor;

        // Segundo anel até o polo
        Cacto.faces[55 + i].cor = cor;

    }

    return Cacto;
}
// ----------------------------------------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------------------------------------- //














// ---------------------------------------------------- FUNÇÕES -------------------------------------------------------- //

// FUNÇÃO QUE VERIFICA SE OUVE COLISÃO ENTRE OS CACTOS(ESFERAS) E O PERSONAGEM CRIANDO UM RETANGULO IMAGINARIO QUE ENVOLVE TODO O OBJETO
bool verificarColisao(const Objeto3D& personagem, double alturaPulo, const EsferaMovel& esfera, double raioEsfera) {

    // Limites do personagem em X
    double personagemMinX = personagem.vertices[0].x;
    double personagemMaxX = personagem.vertices[0].x;
    
    // Limites do personagem em Y
    double personagemMinY = personagem.vertices[0].y + alturaPulo;
    double personagemMaxY = personagem.vertices[0].y + alturaPulo;

    // Verifica o menor e maior de X e Y
    for (const auto& v : personagem.vertices) {
        personagemMinX = min(personagemMinX, v.x);
        personagemMaxX = max(personagemMaxX, v.x);

        personagemMinY = min(personagemMinY, v.y + alturaPulo);
        personagemMaxY = max(personagemMaxY, v.y + alturaPulo);
    }

    // Limites aproximados do cacto (esfera) em X
    double esferaMinX = esfera.centroX - raioEsfera;
    double esferaMaxX = esfera.centroX + raioEsfera;

    // Limites aproximados do cacto (esfera) em Y
    double esferaMinY = esfera.centroY - raioEsfera;
    double esferaMaxY = esfera.centroY + raioEsfera;

    // Verifica se os limites se sobrepõem
    return (personagemMaxX >= esferaMinX && personagemMinX <= esferaMaxX && personagemMaxY >= esferaMinY && personagemMinY <= esferaMaxY);

}









// FUNÇÃO QUE CALCULA NORMAIS DAS FACES (CHAMA FUNÇÕES DE OUTRO ARQUIVO)
void calcularNormais(Objeto3D& objeto) {

    for (auto& face : objeto.faces) {
        const Vetor3& a = objeto.vertices[face.indicesVertices[0]];
        const Vetor3& b = objeto.vertices[face.indicesVertices[1]];
        const Vetor3& c = objeto.vertices[face.indicesVertices[2]];

        Vetor3 ab = subtrair(b, a);
        Vetor3 ac = subtrair(c, a);

        face.normalFace = normalizar(produtoVetorial(ac, ab));
    }

}









// FUNÇÃO PARA CALCULAR O CENTRO DE UMA FACE PARA USAR NA ILUMANAÇÃO
Vetor3 calcularCentroFace(const Objeto3D& objeto, const Face& face) {

    Vetor3 centro = {0.0, 0.0, 0.0};

    for (int indice : face.indicesVertices) {
        const Vetor3& v = objeto.vertices[indice];

        centro.x += v.x;
        centro.y += v.y;
        centro.z += v.z;
    }

    double quantidade = face.indicesVertices.size();

    centro.x /= quantidade;
    centro.y /= quantidade;
    centro.z /= quantidade;

    return centro;

}









// FUNÇÃO QUE CHAMA O ARQUIVO 'ILUMINACAO.CPP' PARA CALCULAR A ILUMINAÇÃO E DESENHA AS FACES
void desenharFaces(SDL_Renderer* renderer, const Objeto3D& objeto, const vector<Vetor3>& verticesProjetados, size_t offset, const Lampada& lampada, const Vetor3& posicaoCamera) {

    // Calcula de todas as faces do objeto 
    for (const auto& face : objeto.faces) {

        // Criando poligono para reaproveitamento do arquivo 'fillpoly.cpp' 
        Poligono poligono;

        for (int indice : face.indicesVertices) {
            const Vetor3& ponto = verticesProjetados[offset + indice];

            poligono.pontos.push_back({
                static_cast<float>(ponto.x),
                static_cast<float>(ponto.y)
            });
        }

        // Calcula o centro da face
        Vetor3 centro = calcularCentroFace(objeto, face);

        // CHAMA O CALCULO DA ILUMINAÇÃO
        CorRGB corIluminada = calcularIluminacao(
            face.cor,
            face.normalFace,
            centro,
            posicaoCamera,
            lampada,
            objeto.ka,
            objeto.kd,
            objeto.ks,
            objeto.n
        );

        // Converte a cor para SDL
        SDL_Color cor = {
            static_cast<Uint8>(corIluminada.r),
            static_cast<Uint8>(corIluminada.g),
            static_cast<Uint8>(corIluminada.b),
            255
        };

        // CHAMA O CALCULO DO FILLPOLY
        preencherPoligono(renderer, poligono, cor);
    }

}











// FUNÇÃO PARA DESENHAR CIRCULO DO SOL (PURAMENTE BELEZA) 
void desenharCirculo(SDL_Renderer* renderer, int centroX, int centroY, int raio, Uint8 r, Uint8 g, Uint8 b, Uint8 alpha = 255) {

    SDL_SetRenderDrawColor(renderer, r, g, b, alpha);

    for (int y = -raio; y <= raio; y++) {

        int largura = static_cast<int>(
            sqrt(raio * raio - y * y)
        );

        SDL_RenderLine(renderer, centroX - largura, centroY + y, centroX + largura, centroY + y);
    }

}











// CRIA A TEXTURA DO TEXTO 
Texto criarTexto(SDL_Renderer* renderer, TTF_Font* fonte, const char* mensagem, SDL_Color cor) {

    Texto texto;

    SDL_Surface* superficie = TTF_RenderText_Blended(
        fonte, mensagem, 0, cor
    );

    if (!superficie) {
        SDL_Log("Erro ao renderizar texto: %s", SDL_GetError());
        return texto;
    }

    texto.textura = SDL_CreateTextureFromSurface(renderer, superficie);

    texto.largura = static_cast<float>(superficie->w);
    texto.altura = static_cast<float>(superficie->h);

    SDL_DestroySurface(superficie);

    return texto;

}











// DESENHA O TEXTO CENTRALIZADO NA TELA
void desenharTextoCentralizado(SDL_Renderer* renderer, const Texto& texto, float centroX, float posicaoY) {

    if (!texto.textura) return;

    SDL_FRect destino = {
        centroX - texto.largura / 2.0f,
        posicaoY,
        texto.largura,
        texto.altura
    };

    SDL_RenderTexture(renderer, texto.textura, nullptr, &destino);

}










// CRIAÇÃO DOS CACTOS DE FUNDO
vector<Objeto3D> criarCactosFundo(int quantidade) {

    vector<Objeto3D> cactosFundo;
    const int quantidadeCactos = quantidade;

    // Centroide da base do cacto original
    Vetor3 centroide = {-60.0, 10.0, 0.0};

    // Gerador de valores aleatórios
    random_device rd;
    mt19937 gerador(rd());

    uniform_real_distribution<double> variacaoX(-13.0, 4.0);
    uniform_real_distribution<double> escalaX(0.65, 1.15);
    uniform_real_distribution<double> escalaY(0.5, 1.30);

    // Posição inicial do primeiro cacto
    double posicaoX = 0.0;

    for (int i = 0; i < quantidadeCactos; i++) {

        // Cria uma cópia do cacto original
        Objeto3D novoCacto = criarCactoFundo();

        // Escalas aleatórias
        double sx = escalaX(gerador);
        double sy = escalaY(gerador);

        // Primeiro cacto permanece na posição original
        if (i > 0) {
            posicaoX += 25.0 + variacaoX(gerador);
        }

        // Aplica escala em relação ao centroide
        for (auto& vertice : novoCacto.vertices) {

            vertice.x = (vertice.x - centroide.x) * sx
                        + centroide.x;

            vertice.y = (vertice.y - centroide.y) * sy
                        + centroide.y;

            // Mantém a coordenada Z original

            // Desloca o cacto horizontalmente
            vertice.x += posicaoX;
        }

        // Recalcula as normais após a transformação
        calcularNormais(novoCacto);

        // Adiciona o cacto ao vetor
        cactosFundo.push_back(novoCacto);
    }

    // Retorna todos os cactos criados
    return cactosFundo;
}


// ------------------------------------------------------------------------------------------------------------------------ //














// FUNÇÃO PRINCIPAL
int main() {

    // CRIAÇÃO DA JANELA
    Janela minhaJanela("Jogo Dinossauro 3D", 1280, 720);

    if (!minhaJanela.estaValida()) {
        return -1;
    }

    // Carrega Icone
    minhaJanela.definirIcone("icone.bmp");


    // CRIAÇÃO DO PERSONAGEM
    Objeto3D Personagem = criarCubo();
    // CALCULA A NORMAL PARA NÃO TER VETOR NULO
    calcularNormais(Personagem);




    // VETOR DE ESFERAS
    vector<EsferaMovel> esferas;
    // PRIMEIRA ESFERA
    esferas.push_back({
        criarEsfera(),
        260.0,
        8.3
    });
    // CALCULA A NORMAL PARA NÃO TER VETOR NULO
    calcularNormais(esferas.back().objeto);
    




    // LUZ DA CENA 
    Lampada lampada = {
        {250.0, 60.0, 30.0}, // Posição
        {250, 250, 250},     // Luz ambiente (RGB)
        {255, 255, 224}      // Luz direta (RGB)
    };






    // CRIAÇÃO DOS CACTOS DE FUNDO
    vector<Objeto3D> cactosFundo = criarCactosFundo(18); // cria com 18 cactos






    
    // ------------------- VARIAVEIS DE CONTROLE ----------------- //

    // Parametros do Sol/Lampada aqui
    // Velocidade do movimento do sol    
    double velocidadeSol = 10;
    // Amplitude do sol (quão pequeno ou grande o arco que ele faz no céu)
    double amplitudeSol = 40.0;
    


    // Todos os parametros da camera aqui
    ParametrosCamera camera;
    // Ponto do mundo onde a camera esta direcionada
    camera.vrp = {90.0f, 25.0f, 0.0f};
    // Ponto no mundo onde a camera esta localizada
    camera.posicaoCamera = {90.0f, 15.0f, 70.0f};
    // Definição do sentido da camera, Y positivo para cima 
    camera.up = {0.0, 1.0, 0.0};
    // Volume de vizualização do mundo em X
    camera.larguraJanela = 160.0;
    // Volume de vizualização do mundo em Y
    camera.alturaJanela = 90.0;
    // Define o plano de corte próximo da camera
    camera.nearPlane = 20.0;
    // Define o plano de corte longe da câmera.
    camera.farPlane = 100.0;
    // Largadura da janela em X no monitor em pixels
    camera.larguraTela = 1280.0;
    // Largadura da janela em Y no monitor em pixels
    camera.alturaTela = 720.0;



    // Todos os parametros de pulo aqui
    // Força da gravidade
    float gravidade = 500.0f;
   


    // Todos os parametros da criação das esferas aqui
    // Intervalo entre a criação de cada esfera
    double intervaloEsferas = 2;
    // Velocidade de rotação em graus por segundo
    double grausPorSegundo = 360.0;

    // Controle de FPS
    int FPS = 8; // quantos milissegundos cada quadro deve ter para executar X quadros por segundo, 60 FPS -> 16 milissegundos, 120 FPS -> 8 milissegundos... 
    // O tempo de processamento tambem conta, então se o jogo estiver pesado, ficará mais lento!

    // -------------------------------------------------------------- //

    // --------------------- VARIAVEIS DE CONTROLE QUE NÃO PODEM MUDAR ------------------------------ //

    // Variavel de controle da janela ativa ou foi fechada 
    bool rodando = true;
    // Variavel que recebe os eventos que acontecerão
    SDL_Event evento;
    // Variavel que controla o deslocamento do sol
    double deslocamentoSol = 0.0;
    // Variavel que armazena a posição inicial do sol 
    Vetor3 lampadaInicial = lampada.posicao;
    // Variavel que armazena altura inicial do sol para calculo do arco
    double posicaoYInicialSol = lampadaInicial.y;
    // Constante PI
    const double PI = 3.14159265358979323846;
    // Raio da esfera/cacto
    double raioEsfera = 11.0;
    // Variavel que controla a altura do pulo
    float alturaPulo = 0.0f;
    // Varivel de controle para saber se o personagem esta no chão
    bool noChao = true;
    // Variavel de controle para controlar a velocidade do pulo
    float velocidadePulo = 0.0f;
    // Variavel de controle para controlar o tempo de criação entre as esferas
    double tempoCriacaoEsfera = 0.0;
    // Variavel de controle para saber se o jogo foi iniciado
    bool jogoIniciado = false;
    // Variavel de controle para saber se o jogo foi encerrado
    bool jogoAcabou = false;
    // Armazena a pontuação atual do jogador.
    int pontuacaoTempo = 0;
    // Armazena o tempo acumulado de sobrevivência do jogador
    float tempoPontuacao = 0.0f;
    // Variavel de controle para armazenar melhor pontuação 
    int melhorPontuacao = 0;

    // ---------------------------------------------------------------------------------------------- //






    
    // Controle de tempo
    Uint64 tempoAnterior = SDL_GetTicks();

    // vetor que amrmazenas todos os vertices do mundo 
    vector<Vetor3> resultado;

    // Obter ponteiro do renderizador da SDL3
    SDL_Renderer* renderer = minhaJanela.obterRenderer(); 

    // Inicializa SDL_ttf
    if (!TTF_Init()) {
        SDL_Log("Erro ao inicializar SDL_ttf: %s", SDL_GetError());
        return -1;
    }

    // Carrega a fonte
    TTF_Font* fonte = TTF_OpenFont("ARLRDBD.ttf", 32);

    // Cores dos textos
    SDL_Color branco = {255, 255, 255, 255}; // Branco
    SDL_Color vermelho = {255, 90, 70, 255}; // Vermelho

    // Texto ao inicializar
    Texto textoComecar = criarTexto(
        renderer,
        fonte,
        "PRESSIONE [ESPAÇO] OU [SETA PARA CIMA] PARA COMECAR",
        branco
    );

    // Texto do fim do jogo 
    Texto linha1 = criarTexto(
    renderer, fonte,
    "FIM DE JOGO!",
    vermelho
    );

    // Texto do fim do jogo 
    Texto linha2 = criarTexto(
        renderer, fonte,
        "PRESSIONE ESPACO PARA RECOMECAR",
        branco
    );

    




    // SOLO MARROM EM BAIXO DA TELA
    SDL_FRect soloRetangulo = {
        0.0f,         // X inicial (canto esquerdo da tela)
        495.0f,       // Y inicial 
        1280.0f,      // Largura (cobre toda a tela horizontalmente)
        225.0f        // Altura da barra
    };

    // SOLO DE TRANSIÇÃO ENTRE O CHÃO E O SOLO
    SDL_FRect solo_chaoRetangulo = {
        0.0f,         // X inicial (canto esquerdo da tela)
        480.0f,       // Y inicial 
        1280.0f,      // Largura (cobre toda a tela horizontalmente)
        15.0f         // Altura da barra
    };

    // CHÃO EM BAIXO DO PERSONAGEM E DOS CACTOS
    SDL_FRect chaoRetangulo = {
        0.0f,         // X inicial (canto esquerdo da tela)
        390.0f,       // Y inicial 
        1280.0f,      // Largura (cobre toda a tela horizontalmente)
        90.0f         // Altura da barra
    };






    // --------------------------------- LOOP PRINCIPAL ---------------------------------//
   
    while (rodando) {

        // Processa os eventos da fila 
        while (SDL_PollEvent(&evento)) {

            // Caso a janela seja fechada
            if (evento.type == SDL_EVENT_QUIT) {
                rodando = false;
            }
            
            // ------------------------------- BOTÕES SENDO CLICADOS -------------------------------------- //

            // Caso alguma tecla foi selecionada (abaixada)
            if (evento.type == SDL_EVENT_KEY_DOWN) {

                // Caso a tecla foi espaço ou seta para cima
                if (evento.key.key == SDLK_SPACE || evento.key.key == SDLK_UP) {

                    // Se o jogo acabou, ESPAÇO ou SETA PARA CIMA reinicia a partida
                    if (jogoAcabou) {

                        if (evento.key.key == SDLK_SPACE || evento.key.key == SDLK_UP) {

                            // Restaura o personagem
                            alturaPulo = 0.0f;
                            velocidadePulo = 0.0f;
                            noChao = true;

                            // zera a pontuação
                            tempoPontuacao = 0.0f;
                            pontuacaoTempo = 0;

                            // Remove todos os cactos antigos
                            esferas.clear();

                            // Cria novamente o primeiro cacto
                            esferas.push_back({
                                criarEsfera(),
                                260.0,
                                8.3
                            });

                            // Reinicia o contador de criação
                            tempoCriacaoEsfera = 0.0;

                            // Libera o jogo novamente
                            jogoAcabou = false;
                            jogoIniciado = true;
                        }
                    }

                    // Se ainda não começou, inicia
                    else if (!jogoIniciado) {
                        jogoIniciado = true;
                    }

                    // Se já começou, permite pular
                    else if (noChao) {
                        velocidadePulo = 240.0f;
                        noChao = false;
                    }

                }
                
                // Aumenta a velocidade do sol
                if (evento.key.key == SDLK_1) {
                    velocidadeSol += 1;
                }

                // Diminui a velocidade do sol
                if (evento.key.key == SDLK_2) {
                    velocidadeSol -= 1;

                    // Impede velocidade negativa
                    if (velocidadeSol < 1) {
                        velocidadeSol = 1;
                    }
                }

                // Aumenta a velocidade das esferas
                if (evento.key.key == SDLK_3) {
                    grausPorSegundo += 60.0;
                }

                // Diminui a velocidade das esferas
                if (evento.key.key == SDLK_4) {
                    grausPorSegundo -= 60.0;

                    // Impede velocidade menor que 60
                    if (grausPorSegundo < 60.0) {
                        grausPorSegundo = 60.0;
                    }
                }
            }  
        }

        // ----------------------------------------------------------------------------------- //





        // Calcula o tempo entre os quadros
        Uint64 tempoAtual = SDL_GetTicks();
        
        // Tempo que passou entre um quadro e outro
        float deltaTime = (tempoAtual - tempoAnterior) / 1000.0f;

        // Deslocamento do sol po quadro
        deslocamentoSol += velocidadeSol * deltaTime;

        // Desloca-se um pouco em X 
        lampada.posicao.x = lampadaInicial.x - deslocamentoSol;

        // Movimento em arco em Y
        double progresso = deslocamentoSol / 310.0;
        lampada.posicao.y = posicaoYInicialSol + amplitudeSol * sin(progresso * M_PI);
        
        // Prepara o calculo do deltatime para o proximo quadro
        tempoAnterior = tempoAtual;

        // Evita saltos muito grandes de tempo
        if (deltaTime > 0.05f) {
            deltaTime = 0.05f;
        }

        



        // Só atualiza o jogo quando ele foi iniciado e ainda não acabou
        if (jogoIniciado && !jogoAcabou) {

            // Calculo da pontuação
            tempoPontuacao += deltaTime;
            pontuacaoTempo = static_cast<int>(tempoPontuacao * 10);

            // Armazena melhor pontuação
            if (pontuacaoTempo > melhorPontuacao) {
                melhorPontuacao = pontuacaoTempo;
            }

            // Atualiza todas as esferas existentes utilizando transformações geometricas
            for (auto& esfera : esferas) {

                double graus = grausPorSegundo * deltaTime;
                double theta = graus * PI / 180.0;
                double m = graus * 2.0 * PI * raioEsfera / 360.0;

                for (auto& vertice : esfera.objeto.vertices) {

                    double x = vertice.x - esfera.centroX;
                    double y = vertice.y - esfera.centroY;

                    double novoX = x * cos(theta) - y * sin(theta) + esfera.centroX - m;

                    double novoY = x * sin(theta) + y * cos(theta) + esfera.centroY;

                    vertice.x = novoX;
                    vertice.y = novoY;
                }

                esfera.centroX -= m;
                calcularNormais(esfera.objeto);
            }

            // Remove as esferas que chegaram ao limite da tela na esquerda
            for (auto it = esferas.begin(); it != esferas.end();) {

                if (it->centroX <= -75.0) {
                    it = esferas.erase(it);
                }
                else {
                    ++it;
                }
            }

            // Controla a criação de novas esferas
            tempoCriacaoEsfera += deltaTime;

            if (tempoCriacaoEsfera >= intervaloEsferas) {

                esferas.push_back({
                    criarEsfera(),
                    260.0,
                    8.3
                });

                calcularNormais(esferas.back().objeto);
                tempoCriacaoEsfera -= intervaloEsferas;
                
            }

            

            // Atualiza a altura do personagem
            alturaPulo += velocidadePulo * deltaTime;

            // Aplica a gravidade
            velocidadePulo -= gravidade * deltaTime;

            // Verifica se o personagem voltou ao chão
            if (alturaPulo <= 0.0f) {

                alturaPulo = 0.0f;
                velocidadePulo = 0.0f;
                noChao = true;
            }

            // Verifica colisão com todas as esferas
            for (const auto& esfera : esferas) {

                if (verificarColisao(
                    Personagem,
                    alturaPulo,
                    esfera,
                    raioEsfera
                )) {
                    jogoAcabou = true;
                    break;
                }
            }
        }

        



        // Limpa a tela (fundo padrão configurado na Janela)
        minhaJanela.limpar();

        // Cria uma cópia dos vértices do personagem
        vector<Vetor3> verticesMundo = Personagem.vertices;
     
        // Aplica a altura do pulo em todos os vértices
        for (auto& vertice : verticesMundo) {

            vertice.y += alturaPulo;

        }

        // Adiciona os vértices de todos os cactos ao mundo
        for (const auto& cacto : cactosFundo) {

            verticesMundo.insert(
                verticesMundo.end(),
                cacto.vertices.begin(),
                cacto.vertices.end()
            );
        }

        // Adiciona todas as esferas ao vetor de vértices do mundo
        for (const auto& esfera : esferas) {

            verticesMundo.insert(
            verticesMundo.end(),
            esfera.objeto.vertices.begin(),
            esfera.objeto.vertices.end()
            );
            
        }
                  
        // Faz novamente a projeção para a tela
        Rasterizador rasterizador(camera);

        // Posição da lampada na janela
        vector<Vetor3> resultadoLampada = rasterizador.projetar({lampada.posicao});

        // Caso o sol chegue no limite na esquerda, volta na posição original
        if (resultadoLampada[0].x < 0) {
            deslocamentoSol = 0.0;
            lampada.posicao = lampadaInicial;
        }

        // Todos os vertices do mundo são rasterizados
        resultado = rasterizador.projetar(verticesMundo);

       

        // ------------------------ RENDERIZAÇÃO DOS VÉRTICES E FACES ----------------------- //
    

        // Cor MARROM
        SDL_SetRenderDrawColor(renderer, 101, 67, 33, 255);
        // Desenha o retângulo preenchido representando o solo
        SDL_RenderFillRect(renderer, &soloRetangulo);

        // Cor MARROM CLARO
        SDL_SetRenderDrawColor(renderer, 160, 115, 70, 255);
        // Desenha o retângulo preenchido representando a transição entre chão e solo
        SDL_RenderFillRect(renderer, &solo_chaoRetangulo);

        // Cor MARROM BEM CLARO
        SDL_SetRenderDrawColor(renderer, 218, 163, 106, 255);
        // Desenha o retângulo preenchido representando o chão
        SDL_RenderFillRect(renderer, &chaoRetangulo);





        // DESENHO DAS FACES DOS OBJETOS NA JANELA
        
        // Define a cor de desenho para VERDE BRILHANTE 
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);         

        // Calcula onde começam os vértices das esferas
        size_t offset = Personagem.vertices.size();

        // Desenha todos os CACTOS de fundo (DESENHA PRIMEIRO PARA FICAREM DE FUNDO)
        for (const auto& cacto : cactosFundo) {

            desenharFaces(renderer, cacto, resultado, offset, lampada, camera.posicaoCamera);

            offset += cacto.vertices.size();
        }
        

        // Desenha as faces do PERSONAGEM
        desenharFaces(renderer, Personagem, resultado, 0, lampada, camera.posicaoCamera);


        // Desenha as faces de cada ESFERA
        for (const auto& esfera : esferas) {

            desenharFaces(renderer, esfera.objeto, resultado, offset, lampada, camera.posicaoCamera);

            offset += esfera.objeto.vertices.size();
        }
        

        




        // DESENHAR VERTICES DO NA JANELA
        /*
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        for (const auto& v : resultado) {
           
            SDL_FRect pontoVisivel = {
                static_cast<float>(v.x - 2.0),
                static_cast<float>(v.y - 2.0),
                2.0f,
                2.0f
            };
            SDL_RenderFillRect(renderer, &pontoVisivel);
        }
        */





        // DESENHAR PAINEIS E LETRAS QUANDO INICIA OU ACABA O JOGO
        if (!jogoIniciado) {

            // Painel escuro atrás do texto
            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 130);

            SDL_FRect painel = {140, 185, 1000, 100};
            SDL_RenderFillRect(renderer, &painel);

            desenharTextoCentralizado(renderer, textoComecar, 640.0f, 220.0f);

            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
        } else if (jogoAcabou) {

            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 170);

            SDL_FRect painel = {180, 185, 920, 100};
            SDL_RenderFillRect(renderer, &painel);

            desenharTextoCentralizado(renderer, linha1, 640.0f, 195.0f);

            desenharTextoCentralizado(renderer, linha2, 640.0f, 235.0f);

            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
        }







        // DESENHO DO SOL DE FORMA BONITA  
            
        int x = static_cast<int>(resultadoLampada[0].x);
        int y = static_cast<int>(resultadoLampada[0].y);

        // Brilho externo
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

        desenharCirculo(renderer, x, y, 28, 255, 200, 0, 35);
        desenharCirculo(renderer, x, y, 22, 255, 215, 0, 65);

        // Corpo do sol
        desenharCirculo(renderer, x, y, 15, 255, 190, 0, 255);

        // Centro mais claro
        desenharCirculo(renderer, x - 3, y - 3, 9, 255, 235, 90, 255);

        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
         





        // ESCREVER AS PONTUAÇÕES NA JANELA NO CANTO SUPERIOR DIREITO
        char valorPontuacao[50];

        snprintf(valorPontuacao, sizeof(valorPontuacao), "PONTUAÇÃO: %d", pontuacaoTempo);

        // Cria a textura atualizada da pontuação
        Texto textoAtual = criarTexto(renderer, fonte, valorPontuacao, branco);

        // Posiciona no canto superior direito
        SDL_FRect destinoPontuacao = {
            1280.0f - textoAtual.largura - 30.0f,
            20.0f,
            textoAtual.largura,
            textoAtual.altura
        };

        SDL_RenderTexture(renderer, textoAtual.textura, nullptr, &destinoPontuacao);

        SDL_DestroyTexture(textoAtual.textura);

        char valorMelhorPontuacao[50];

        snprintf(valorMelhorPontuacao, sizeof(valorMelhorPontuacao), "RECORDE: %d", melhorPontuacao);

        // Cria a textura atualizada da melhor pontuação
        Texto textoMelhor = criarTexto(renderer, fonte, valorMelhorPontuacao, branco);

        // Posiciona no canto superior direito abaixo da outra pontuação
        SDL_FRect destinoMelhor = {
            1280.0f - textoMelhor.largura - 30.0f,
            60.0f,
            textoMelhor.largura,
            textoMelhor.altura
        };

        SDL_RenderTexture(renderer, textoMelhor.textura, nullptr, &destinoMelhor);

        SDL_DestroyTexture(textoMelhor.textura);
                
        




        // Apresenta o buffer renderizado na janela
        minhaJanela.apresentar();

        // Controla a taxa de quadros 
        SDL_Delay(FPS);

    }

    // --------------------------------- FIM DO LOOP PRINCIPAL ---------------------------------//

    // FINALIZA OS LIXOS DE MEMORIA
    SDL_DestroyTexture(textoComecar.textura);
    SDL_DestroyTexture(linha1.textura);
    SDL_DestroyTexture(linha2.textura);

    TTF_CloseFont(fonte);
    TTF_Quit();

    return 0;

}