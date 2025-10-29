
/*
 * Arquivo: canva.h
 * Autor: Murilo Sousa Ferreira
 * Data: 15/09/2025
 * Descrição: Definição da estrutura Canvas e todas as operações disponíveis para manipulação de tela de caracteres coloridos
 * Cores disponíveis: R(Red), G(Green), B(Blue), Y(Yellow), M(Magenta), C(Cyan), W(White), K(Black)
 * Disciplina: INF 112 - Programação II
 */

struct Canva {  
    int largura;  //número de colunas do Canva
    int altura;  //número de linhas do Canva
    char** pixels;  //matriz de caracteres
    char** cores;  //matriz de cores
};
void CriarCanvas(Canva &canvas,int largura, int altura);  //vai liberar toda memória alocada dinamicamente para o Canva
void DestruirCanvas(Canva &canvas);  //libera essa memória alocada dinamicamente para o Canva
void ImprimirCanvas(const Canva &canvas);  //exibe o canvas no console com cores e bordas
void DesenharPonto(Canva &canvas, int x, int y, char simbolo, char cor);  //desenha um caractere colorido em uma coordenada específica
void DesenharLinha(Canva &canvas, int x1, int y1, int x2, int y2, char simbolo, char cor);  //desenha uma linha reta horizontal ou vertical entre dois pontos
void DesenharRetangulo(Canva &canvas, int x, int y, int largura, int altura, char simbolo, char cor);  //desenha apenas as bordas de um retângulo
void DesenharRetanguloPreenchido(Canva &canvas, int x, int y, int largura, int altura, char simbolo, char cor);  //desenha um retângulo totalmente preenchido
void RedimensionarCanvas(Canva &canvas, int novalargura, int novaAltura);  //altera o tamanho do canvas preservando o conteúdo existente
void SobreporCanvas(Canva &destino, const Canva &origem1, const Canva &origem2);  //combina dois canvas criando um terceiro com sobreposição
bool CompararCanvas(const Canva &canvas1, const Canva &canvas2);  //verifica se dois canvas são completamente idênticos