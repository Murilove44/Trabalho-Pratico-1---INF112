
/*
 * Arquivo: canva.cpp
 * Autor: Murilo Sousa Ferreira
 * Data: 15/09/2025
 * Descrição: Implementação do TAD Canva para manipulação de tela de caracteres coloridos
 * Disciplina: INF 112 - Programação II
 */

#include <iostream>
#include "canva.h"

std::string GetColorCode(char cor) {
    switch (toupper(cor)) {
        case 'K': return "\033[30m"; // Black
        case 'R': return "\033[31m"; // Red
        case 'G': return "\033[32m"; // Green
        case 'Y': return "\033[33m"; // Yellow
        case 'B': return "\033[34m"; // Blue
        case 'M': return "\033[35m"; // Magenta
        case 'C': return "\033[36m"; // Cyan
        case 'W': return "\033[37m"; // White
        default: return "\033[0m";  // Código para Resetar/Padrão
    }
}

const std::string RESET = GetColorCode(' ');

void CriarCanvas(Canva &canvas,int largura, int altura){
    if (largura <= 0 || altura <= 0) {
        std::cerr << "largura ou altura fornecidas sao invalidas\n";
        return;
    }
    //definindo as dimensões do Canva
    canvas.largura = largura;
    canvas.altura = altura;
    canvas.pixels = new char*[altura];  //alocando a matriz de pixels
    for(int i=0;i<altura;i++){
        canvas.pixels[i] = new char[largura];
        for(int j=0;j<largura;j++){
            canvas.pixels[i][j] = ' ';  //e inicializando-os com um espaço em branco
        }
    }
    //aloca a matriz de cores
    canvas.cores = new char*[altura];
    for(int i=0;i<altura;i++){
        canvas.cores[i] = new char[largura];
        for(int j=0;j<largura;j++){
            canvas.cores[i][j] = 'B';  //incializa todas as cores com Azul (escolha pessoal)
        }
    }
}
void DestruirCanvas(Canva &canvas){
    if (canvas.pixels != nullptr){  //se as matrizes foram alocadas
        for(int i=0;i < canvas.altura;i++){
            delete[] canvas.pixels[i];  //suas cores e pixels são deletados, liberando memória
            delete[] canvas.cores[i];
        }
        //liberar as linhas da matriz de ponteiros
        delete[] canvas.pixels;
        delete[] canvas.cores;
        //e resetar os ponteiros para nullptr
        canvas.pixels = nullptr;
        canvas.cores = nullptr;
    }
}

void ImprimirCanvas(const Canva &canvas){
    std::cout << "-";
    for (int i=0; i<canvas.largura; i++) {  //imprime a borda horizontal da "tela"
        std::cout << "-";
    }
    std::cout << "-" << std::endl;
    
    for (int i=0; i<canvas.altura; i++) {  //imprime o conteúdo do Canva com as cores correspondentes
        std::cout << "|";  //imprime as bordas verticais da tela
        for (int j=0; j<canvas.largura; j++) {
            std::cout << GetColorCode(canvas.cores[i][j]) << canvas.pixels[i][j] << RESET; //reseta a cor do sonsole pra que o prox caractere não seja afetado
        }
        std::cout << "|" << std::endl;  //imprime as bordas verticais da tela
    }
    
    std::cout << "-";
    for (int i=0; i<canvas.largura; i++) {  //imprime a borda horizontal da "tela"
        std::cout << "-";
    }
    std::cout << "-" << std::endl;
}
void DesenharPonto(Canva &canvas, int x, int y, char simbolo, char cor){
    if(x < 0 || x >= canvas.largura || y < 0 || y >= canvas.altura){  //se o ponto estiver fora do limite do canvas
        std::cerr << "Erro! coordenadas invalidas\n";
    }
    else {
        canvas.pixels[y][x] = simbolo;  //representamos o seu símbolo. Importante lembrar que "y" representa as linhas da sua matriz e "x" coluna
        canvas.cores[y][x] = cor;  //e sua cor correspondente
    }
}
void DesenharLinha(Canva &canvas, int x1, int y1, int x2, int y2, char simbolo, char cor){
    if(x1 < 0 || x1 >= canvas.largura || y1 < 0 || y1 >= canvas.altura || x2 < 0 || x2 >= canvas.largura || y2 < 0 || y2 >= canvas.altura){
        std::cerr << "Erro! coordenadas invalidas\n";
    }
    if(x1 != x2 && y1 != y2){  //verifica se a linha não é horizontal nem vertical
        std::cerr << "Erro! sua linha nao e perfeitamente horizontal ou vertical\n";
        return;  //sai da função
    }
    if (y1 == y2) {  //se as coordenadas em y forem iguais, ele desenha a linha horizontal
        if (x1 > x2) {  //Se a coordenada x1 for maior que x2, eles são trocados
            int temp = x1;  //para isso, utilizamos uma variável temporária
            x1 = x2;
            x2 = temp;
        }
        for (int i = x1; i <= x2; i++) {  //percorre os pontos entre x1 e x2, incuindo-os
            DesenharPonto(canvas, i, y1, simbolo, cor);  //e desenha um ponto em cada coordenada (i,y1)
        }
    }
    else {
        if (y1 > y2) {  //Se a coordenada y1 for maior que y2, eles são trocados (mesmo esquema anterior)
            int temp = y1;  //mesmo esquema também, temp é uma variável auxiliar
            y1 = y2;
            y2 = temp;
        }
        for (int j = y1; j <= y2; j++) {
            DesenharPonto(canvas, x1, j, simbolo, cor);  //e desenha um ponto em cada coordenada (x1, j)
        }
    }
}
void DesenharRetangulo(Canva &canvas, int x, int y, int largura, int altura, char simbolo, char cor){
    if (x < 0 || y < 0 || x + largura > canvas.largura || y + altura > canvas.altura) {  //verifica se as coordenadas do retângulo e seu tamanho estão fora do limite do canvas
        std::cerr << "Erro! O retangulo esta fora dos limites do canvas!\n";
        return;
    }
    DesenharLinha(canvas, x, y, x + largura - 1, y, simbolo, cor);  //desenha a linha superior do retângulo, do ponto (x,y) até (x + largura - 1, y), pois, um retângulo de largura 5 inclui os pontos 0, 1, 2, 3 e 4
    DesenharLinha(canvas, x, y + altura - 1, x + largura - 1, y + altura - 1, simbolo, cor);  //mesma coisa, mas agora usamos 'altura - 1' para encontrar a coordenada y correta
    DesenharLinha(canvas, x, y, x, y + altura - 1, simbolo, cor);  //linha da esquerda
    DesenharLinha(canvas, x + largura - 1, y, x + largura - 1, y + altura - 1, simbolo, cor);  //e a linha da direita
}
void DesenharRetanguloPreenchido(Canva &canvas, int x, int y, int largura, int altura, char simbolo, char cor){
    if (x < 0 || x + largura > canvas.largura || y < 0 || y + altura > canvas.altura) {
        std::cerr << "Erro! O retangulo esta fora dos limites do canvas." << std::endl;
        return;
    }
    for(int i=0;i<altura;i++){  //percorre cada linha e coluna dentro da área do retângulo
        for(int j=0;j<largura;j++){
            DesenharPonto(canvas, x+j, y+i, simbolo, cor);  //e desenha um ponto em cada coordenada para preencher o retângulo, "x+j" é usada como coordenada para se mover horizontalmente, pois j reresenta coluna. Analogamente, "y+i" é usada para se mover verticalmente
        }
    }
}
void RedimensionarCanvas(Canva &canvas, int novaLargura, int novaAltura){
    if(novaLargura <= 0 || novaAltura <= 0){  //verifica se as novas dimensões são válidas (maiores que zero)
        std::cerr << "Erro! largura ou altura fornecidas sao invalidas\n";
        return;
    }
    Canva canvatemp;  //nova variável do tipo Canva, para as novas dimensões
    CriarCanvas(canvatemp, novaLargura, novaAltura);  //chama a função CriarCanvas para alocar a nova matriz com o novo tamanho
    //essas variáveis vão armazenar a largura e altura de interseção entre os canvas
    int largura_comum;
    int altura_comum;
    //determinando a menor largura entre o canvas original e o novo
    if (canvas.largura < novaLargura) {
        largura_comum = canvas.largura;
    } else {
        largura_comum = novaLargura;
    }
    for(int i=0;i<altura_comum;i++){
        for(int j=0;j<largura_comum;j++){
            canvatemp.pixels[i][j] = canvas.pixels[i][j];  //copia o conteúdo do canvas original para o temporário
            canvatemp.cores[i][j] = canvas.cores[i][j];
        }
    }
    DestruirCanvas(canvas);
    canvas = canvatemp;
}
void SobreporCanvas(Canva &destino, const Canva &origem1, const Canva &origem2){
    //se as dimensões das duas telas de origem forem diferentes, a função acaba logo após a mensagem de erro
    if (origem1.largura != origem2.largura || origem1.altura != origem2.altura) {
        std::cerr << "Erro! a operacao so e valida se as duas canvas de origem tiverem as mesmas dimensoes\n";
        return;
    }
    CriarCanvas(destino, origem1.largura, origem1.altura); //cria um canvas de destino com as mesmas dimensões das telas de origem
    for (int i = 0; i < destino.altura; i++) {
        for (int j = 0; j < destino.largura; j++) {
            if (origem2.pixels[i][j] != ' ') {  //verifica se o pixel da segunda tela de origem não está vazio
                DesenharPonto(destino, j, i, origem2.pixels[i][j], origem2.cores[i][j]);
            }
            else {  //se ele tiver, usa o pixel da primeira tela
                DesenharPonto(destino, j, i, origem1.pixels[i][j], origem1.cores[i][j]);
            }
        }
    }
}
bool CompararCanvas(const Canva &canvas1, const Canva &canvas2){
    if(canvas1.largura != canvas2.largura || canvas1.altura != canvas2.altura){  //se as dimensões não forem iguais, sai da função retornando falso
        return false;
    }
    //se passar desse teste...
    for(int i=0;i<canvas1.altura;i++){
        for(int j=0;j<canvas1.largura;j++){
            if(canvas1.pixels[i][j] != canvas2.pixels[i][j] || canvas1.cores[i][j] != canvas2.cores[i][j]){  //verifica linha e coluna e compara todos os elementos, pixels e cores
                return false;
            }
        }
    }
    return true;  //se não cair em nenhum dos if's, quer dizer que os canvas são iguais. Logo, a função retorna true
}