#include <iostream>
#include <string>

std::string GetColorCode(char cor) {
    switch (cor) {
        case 'K': return "\033[30m"; // Black
        case 'R': return "\033[31m"; // Red
        case 'G': return "\033[32m"; // Green
        case 'Y': return "\033[33m"; // Yellow
        case 'B': return "\033[34m"; // Blue
        case 'M': return "\033[35m"; // Magenta
        case 'C': return "\033[36m"; // Cyan
        case 'W': return "\033[37m"; // White
        default:  return "\033[0m";  // Código para Resetar/Padrão
    }
}

int main() {

    const std::string RESET = GetColorCode(' '); 

    // --- Exemplo de Uso ---
    
    std::cout << "Este texto usa a cor padrao do terminal." << std::endl;

    // 1. Pega o código da cor desejada (ex: Vermelho 'R')
    // 2. Imprime o texto
    // 3. Imprime o código de RESET para voltar ao normal
    std::cout << GetColorCode('R') << "Este texto esta em vermelho." << RESET << std::endl;
    std::cout << GetColorCode('G') << "Este texto esta em verde." << RESET << std::endl;
    std::cout << GetColorCode('B') << "Este texto esta em azul." << RESET << std::endl;

    // Você também pode combinar cores em uma única linha
    std::cout << "Voce pode ter " << GetColorCode('M') << "varias cores na " << GetColorCode('C') 
              << "mesma linha" << RESET << "!" << std::endl;

    return 0;
}