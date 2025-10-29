
/*
 * Arquivo: main.cpp
 * Autor: Murilo Sousa Ferreira
 * Data: 15/09/2025
 * Descrição: Este arquivo demonstrará o uso de todas as
 * funcionalidades do TAD Canva, como a criação, manipulação, e destruição de telas.
 * Disciplina: INF 112 - Programação II
 */

#include <iostream>
#include "canva.h"

int main () {
    //exemplo do pdf do roteiro, literalmente
    Canva tela;  //declara uma variável tela do tipo Canva
    CriarCanvas(tela, 40, 12);  //criar uma tela 40x12
    ImprimirCanvas(tela);  //imprime essa tela
    DesenharPonto(tela, 5, 2, '@', 'R');  //desenha um ponto, fornecendo as coordenadas, o simbolo e sua respectiva cor
    DesenharPonto(tela, 8, 5, '@', 'G');  //o memsmo
    ImprimirCanvas(tela);  //imprime de novo
    DesenharLinha(tela, 2, 8, 15, 8, '=', 'B');  //desenha uma linha azul, da coordenada (2,8) até 15,8
    ImprimirCanvas(tela);  //imprime o desenho atual
    DesenharRetangulo(tela, 18, 1, 12, 5, '#', 'Y');  //desenha as bordas de um retangulo, com tais coordenadas, de cor amarela
    ImprimirCanvas(tela);  //imprime o resultado
    DesenharRetanguloPreenchido(tela, 28, 7, 10, 4, '*', 'C');  //desenha um retãngulo preenchido com ciano, em (28,7) com 10 de largura e 4 de altura
    ImprimirCanvas(tela);  //imprime o resultado
    Canva telaA, telaB, telaResultante;  //declara novas variáveis para demonstrar a sobreposição e comparação
    CriarCanvas(telaA, 20, 8);  //cria uma tela 20x8
    CriarCanvas(telaB, 20, 8);  //mesma coisa
    DesenharRetangulo(telaA, 1, 1, 10, 6, 'A', 'M') ;  //desenha um retângulo magenta na tela A
    DesenharRetanguloPreenchido(telaB, 5, 3, 12, 4, 'B', 'G');  //desenha um retângulo magenta na tela B
    ImprimirCanvas(telaA);  //imprime somente a tela A
    ImprimirCanvas(telaB);  //imprime somente a tela B
    SobreporCanvas(telaResultante, telaA, telaB);  //cria a telaResultante sobrepondo tela A e tela B
    ImprimirCanvas(telaResultante);  //imrpime o resultado
    std::cout << "\n7. Comparando Tela A e Tela B... " << std :: endl;
    std::cout << " Resultado: "
    << (CompararCanvas( telaA, telaB) ? " Iguais " : " Diferentes ")  //chama CompararCanvas e imprime "Iguais" ou "Diferentes" dependendo do resultado
    << std::endl;
    DestruirCanvas(tela);  //libera a memória da tela principal
    DestruirCanvas(telaA);  //libera a memória da tela A
    DestruirCanvas(telaB);  //libera a memória da tela B
    DestruirCanvas(telaResultante);

    return 0;
}