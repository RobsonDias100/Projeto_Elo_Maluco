#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <random>
#include <map>


enum class Cor { Vermelho, Verde, Amarelo, Branco, Vazio }; // Enum para representar as cores poss�veis de uma face
enum class Parte { Superior, Intermediario, Inferior, Vazio }; // Enum para representar as partes poss�veis de uma face

struct Face { //Estrutura que representa a face
    Cor cor;
    Parte parte;
};

class EloMaluco { // Classe que representa o jogo Elo Maluco
private:

    std::vector<std::vector<Face>> estadoAtual;   // Estado atual do cubo (uma matriz 4x4 de faces)

    std::vector<int> passos;  // Lista de passos realizados para resolver o cubo

    std::vector<std::vector<std::vector<Face>>> estadosVisitados;  // Lista de estados j� visitados para evitar ciclos

    Face interpretarFace(const std::string& valor) { // Fun��o para interpretar uma string e converter em uma face do cubo

        Face face;
        if (valor == "vms") { face.cor = Cor::Vermelho; face.parte = Parte::Superior; }
        else if (valor == "ams") { face.cor = Cor::Amarelo; face.parte = Parte::Superior; }
        else if (valor == "vds") { face.cor = Cor::Verde; face.parte = Parte::Superior; }
        else if (valor == "brs") { face.cor = Cor::Branco; face.parte = Parte::Superior; }
        else if (valor == "vmm") { face.cor = Cor::Vermelho; face.parte = Parte::Intermediario; }
        else if (valor == "amm") { face.cor = Cor::Amarelo; face.parte = Parte::Intermediario; }
        else if (valor == "vdm") { face.cor = Cor::Verde; face.parte = Parte::Intermediario; }
        else if (valor == "brm") { face.cor = Cor::Branco; face.parte = Parte::Intermediario; }
        else if (valor == "vmi") { face.cor = Cor::Vermelho; face.parte = Parte::Inferior; }
        else if (valor == "ami") { face.cor = Cor::Amarelo; face.parte = Parte::Inferior; }
        else if (valor == "vdi") { face.cor = Cor::Verde; face.parte = Parte::Inferior; }
        else if (valor == "bri") { face.cor = Cor::Branco; face.parte = Parte::Inferior; }
        else if (valor == "vzo") { face.cor = Cor::Vazio; face.parte = Parte::Vazio; }
        return face;
    }

       // Fun��o para verificar se dois estados do cubo s�o iguais
       bool estadosIguais(const std::vector<std::vector<Face>>& estado1,
                      const std::vector<std::vector<Face>>& estado2) const {
        for (size_t i = 0; i < estado1.size(); ++i) {
            for (size_t j = 0; j < estado1[i].size(); ++j) {
                if (estado1[i][j].cor != estado2[i][j].cor ||
                    estado1[i][j].parte != estado2[i][j].parte) {
                    return false;
                }
            }
        }
        return true;
    }

     // Fun��o para verificar se o estado atual j� foi visitado anteriormente
    bool estadoJaVisitado() const {
        for (const auto& estado : estadosVisitados) {
            if (estadosIguais(estado, estadoAtual)) {
                return true;
            }
        }
        return false;
    }


    // Fun��o para mover uma face vazia em uma dire��o espec�fica
    void moverFace(int linhaOffset, int colunaOffset) {
        for (int i = 0; i < estadoAtual.size(); ++i) {
            for (int j = 0; j < estadoAtual[i].size(); ++j) {
                if (estadoAtual[i][j].cor == Cor::Vazio) {
                    int novaLinha = i + linhaOffset;
                    int novaColuna = j + colunaOffset;

                     // Verifica se a nova posi��o est� dentro dos limites da matriz
                    if (novaLinha >= 0 && novaLinha < estadoAtual.size() &&
                        novaColuna >= 0 && novaColuna < estadoAtual[i].size()) {
                        std::swap(estadoAtual[i][j], estadoAtual[novaLinha][novaColuna]);
                    }
                    return;
                }
            }
        }
    }

    void rotacionarDireita(Parte parte) {
    if (parte == Parte::Superior) {
        std::rotate(estadoAtual[0].rbegin(), estadoAtual[0].rbegin() + 1, estadoAtual[0].rend());
    }
    else if (parte == Parte::Inferior) {
        std::rotate(estadoAtual[3].rbegin(), estadoAtual[3].rbegin() + 1, estadoAtual[3].rend());
    }
}

    void rotacionarEsquerda(Parte parte) {
    if (parte == Parte::Superior) {
        std::rotate(estadoAtual[0].begin(), estadoAtual[0].begin() + 1, estadoAtual[0].end());
    }
    else if (parte == Parte::Inferior) {
        std::rotate(estadoAtual[3].begin(), estadoAtual[3].begin() + 1, estadoAtual[3].end());
    }
}

    void aplicarAcao(int acao) {
        auto estadoAntes = estadoAtual; // Guarda o estado atual para reverter caso necess�rio

        // Executa a a��o com base no c�digo da a��o
        switch (acao) {
            case 1: moverFace(1, 0); break; //mfb
            case 2: rotacionarEsquerda(Parte::Superior); break; //rse
            case 3: rotacionarDireita(Parte::Inferior); break; //rsd
            case 4: rotacionarEsquerda(Parte::Inferior); break; //rie
            case 5: moverFace(-1, 0); break; //mfc
            case 6: rotacionarDireita(Parte::Superior); break; //rsd
        }
        if (estadosIguais(estadoAntes, estadoAtual)) {
            estadoAtual = estadoAntes;
        }
    }

    // Fun��o para verificar se o cubo est� na solu��o final
    bool verificarSolucao() const {
    for (int col = 0; col < 4; col++) {
        if (estadoAtual[3][col].cor == Cor::Vazio) {
            continue;
        }

        Cor corReferencia = estadoAtual[0][col].cor;

        // Verifica se todas as partes da coluna est�o iguais e corretas
        if (!(estadoAtual[0][col].parte == Parte::Superior &&
              estadoAtual[1][col].cor == corReferencia &&
              estadoAtual[1][col].parte == Parte::Intermediario &&
              estadoAtual[2][col].cor == corReferencia &&
              estadoAtual[2][col].parte == Parte::Intermediario &&
              estadoAtual[3][col].cor == corReferencia &&
              estadoAtual[3][col].parte == Parte::Inferior)) {
            return false;
        }
    }
    return true;
    }


    // Fun��o para buscar uma solu��o para o jogo de forma recursiva
    bool buscarSolucao(int profundidade) {
        if (verificarSolucao()) {
            return true;
        }


        if (profundidade >= 50) {
            return false;
        }

        // Adiciona o estado atual � lista de estados visitados
        estadosVisitados.push_back(estadoAtual);
        std::vector<std::vector<Face>> estadoOriginal = estadoAtual;

     // Testa todas as a��es poss�veis
        for (int acao = 1; acao <= 6; ++acao) {
            aplicarAcao(acao);  // Aplica a a��o

            if (!estadoJaVisitado()) {  // Verifica se o estado n�o foi visitado
                passos.push_back(acao);  // Adiciona a a��o aos passos

                // Chama recursivamente para buscar a solu��o
                if (buscarSolucao(profundidade + 1)) {
                    return true;
                }

                // Reverte a a��o se n�o encontrar solu��o
                estadoAtual = estadoOriginal;
                passos.pop_back();
            }
        }
        return false;  // Retorna false se nenhuma solu��o for encontrada
    }

    // Fun��o para obter a string representativa da cor
    std::string obterCorString(Cor cor) const {
        switch (cor) {
            case Cor::Vermelho: return "vm";
            case Cor::Verde: return "vd";
            case Cor::Amarelo: return "am";
            case Cor::Branco: return "br";
            default: return "vzo";
        }
    }

    // Fun��o para obter a string representativa da parte
    std::string obterParteString(Parte parte) const {
        switch (parte) {
            case Parte::Superior: return "s";
            case Parte::Intermediario: return "m";
            case Parte::Inferior: return "i";
            case Parte::Vazio: return "o";
        }
    }

public:
    EloMaluco() {}

    void exibirEstadoAtual() const {
    std::cout << "\nEstado atual do jogo:\n";
    exibirEstado();
}

 // Fun��o para exportar os dados do jogo para um arquivo XML
    void exportarDadosXML(const std::string& nomeArquivo) const {
    std::ofstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        std::cerr << "Erro ao abrir o arquivo para exportacao!" << std::endl;
        return;
    }

    arquivo << "<Elo Maluco>\n";

    arquivo << "  <EstadoInicial>\n";
    for (const auto& linha : estadoAtual) {
        arquivo << "    <Linha>\n";
        for (const auto& face : linha) {
            arquivo << "      <Face cor=\"" << obterCorString(face.cor)
                    << "\" parte=\"" << obterParteString(face.parte) << "\" />\n";
        }
        arquivo << "    </Linha>\n";
    }
    arquivo << "  </EstadoInicial>\n";

    arquivo << "  <Acoes>\n";
    for (size_t i = 0; i < passos.size(); ++i) {
        arquivo << "    <Acao numero=\"" << (i + 1) << "\">"
                << descreverAcao(passos[i]) << "</Acao>\n";
    }
    arquivo << "  </Acao>\n";
    arquivo << "</Elo Maluco>\n";

    arquivo.close();
    std::cout << "Dados exportados com sucesso para " << nomeArquivo << std::endl;
}


    void carregarEstadoInicial(const std::string &arquivo) {
        std::ifstream file(arquivo);
        if (!file.is_open()) {
            std::cerr << "Erro ao abrir o arquivo!" << std::endl;
            return;
        }

        std::map<std::string, int> esperado = {
            {"vms", 1}, {"ams", 1}, {"vds", 1}, {"brs", 1},
            {"vmm", 2}, {"amm", 2}, {"vdm", 2}, {"brm", 1},
            {"vmi", 1}, {"ami", 1}, {"vdi", 1}, {"bri", 1},
            {"vzo", 1}
        };
        std::map<std::string, int> contador;

        for (const auto& par : esperado) {
            contador[par.first] = 0;
        }

        estadoAtual.clear();
        std::string line;
        std::vector<Face> row;

        while (getline(file, line)) {
            std::string::size_type start = line.find("<col>");
            std::string::size_type end = line.find("</col>");

            if (start != std::string::npos && end != std::string::npos) {
                std::string valor = line.substr(start + 5, end - (start + 5));

                if (esperado.find(valor) == esperado.end()) {
                    std::cerr << "Elemento invalido encontrado: " << valor << std::endl;
                    estadoAtual.clear();
                    return;
                }

                contador[valor]++;
                if (contador[valor] > esperado[valor]) {
                    std::cerr << "Elemento repetido encontrado alem do limite: " << valor << std::endl;
                    estadoAtual.clear();
                    return;
                }

                Face face = interpretarFace(valor);
                row.push_back(face);
            }

            if (line.find("</row>") != std::string::npos && !row.empty()) {
                estadoAtual.push_back(row);
                row.clear();
            }
        }

        file.close();

        for (const auto& par : esperado) {
            if (contador[par.first] != par.second) {
                std::cerr << "Elemento com contagem incorreta: " << par.first
                          << " (esperado: " << par.second
                          << ", encontrado: " << contador[par.first] << ")" << std::endl;
                return;
            }
        }

        std::cout << "Arquivo carregado com sucesso!" << std::endl;
    }

    void gerarEstadoAleatorio() {
        std::vector<std::string> combinacoesValidas = {
            "vms", "ams", "vds", "brs",
            "vmm", "amm", "vdm", "brm",
            "vmm", "amm", "vdm", "vzo",
            "vmi", "ami", "vdi", "bri"
        };

        std::random_device rd; // Gera uma semente n�o-determin�stica
        std::mt19937 generator(rd()); // Mersenne Twister: algoritmo de gera��o de n�meros pseudo-aleat�rios
        std::shuffle(combinacoesValidas.begin(), combinacoesValidas.end(), generator);

        estadoAtual.clear();
        int index = 0;
        for (int i = 0; i < 4; ++i) {
            std::vector<Face> linha;
            for (int j = 0; j < 4; ++j) {
                Face face = interpretarFace(combinacoesValidas[index++]);
                linha.push_back(face);
            }
            estadoAtual.push_back(linha);
        }
    }

    void exibirEstado() const {
        for (const auto& linha : estadoAtual) {
            for (const auto& face : linha) {
                std::cout << obterCorString(face.cor) << "-" << obterParteString(face.parte) << " ";
            }
            std::cout << std::endl;
        }
    }

    std::string descreverAcao(int acao) const {
        switch (acao) {
            case 1: return "Mover Face Baixo-Cima (mfb)";
            case 2: return "Rotacionar Superior Esquerda (rse)";
            case 3: return "Rotacionar Inferior Direita (rid)";
            case 4: return "Rotacionar Inferior Esquerda (rie)";
            case 5: return "Mover Face Cima-Baixo (mfc)";
            case 6: return "Rotacionar Superior Direita (rsd)";
            default: return "Acao Invalida";
        }
    }

    void exibirPassos(bool exibirEstadoAtualFlag = false) const {
    if (passos.empty()) {
        std::cout << "Nenhum passo necessario - estado ja resolvido ou solucao nao encontrada.\n";
        return;
    }

    std::cout << "\nSequencia de passos para solucao:\n";
    for (size_t i = 0; i < passos.size(); ++i) {
        std::cout << "Passo " << (i + 1) << ": " << descreverAcao(passos[i]) << "\n";
        if (exibirEstadoAtualFlag) {
            exibirEstadoAtual();
        }
    }
    std::cout << "\nEstado final:\n";
    exibirEstado();
}


    bool resolver(bool exibirEstadoAtual = false) {
    passos.clear();
    estadosVisitados.clear();
    return buscarSolucao(0);
}
};

int main() {
    EloMaluco jogo;
    int opcao;

    std::cout << "Bem-vindo ao jogo Elo Maluco!" << std::endl;
    std::cout << "Escolha uma opcao:" << std::endl;
    std::cout << "1. Carregar estado inicial de um arquivo XML" << std::endl;
    std::cout << "2. Gerar estado inicial aleatorio" << std::endl;
    std::cout << "Digite sua escolha: ";
    std::cin >> opcao;

    if (opcao == 1) {
        std::string nomeArquivo;
        std::cout << "Digite o nome do arquivo XML: ";
        std::cin >> nomeArquivo;
        jogo.carregarEstadoInicial(nomeArquivo);
    } else if (opcao == 2) {
        jogo.gerarEstadoAleatorio();
    } else {
        std::cout << "Opcao invalida. Encerrando o programa." << std::endl;
        return 1;
    }

    std::cout << "\nEstado inicial:" << std::endl;
    jogo.exibirEstado();

    char verEstadoAtual;

    std::cout << "Deseja ver o estado atual apos cada passo? (s/n): ";

    std::cin >> verEstadoAtual;

    std::cout << "Buscando solucao... ";


    if (jogo.resolver(verEstadoAtual == 's' || verEstadoAtual == 'S')) {
        std::cout << "\nSolucao encontrada!" << std::endl;

        char escolha;
        std::cout << "Deseja ver o passo a passo? (s/n): ";
        std::cin >> escolha;

        if (escolha == 's' || escolha == 'S') {
            jogo.exibirPassos(verEstadoAtual == 's' || verEstadoAtual == 'S');
             jogo.exportarDadosXML("dados.xml");

        } else {
            std::cout << "\nEstado final:" << std::endl;
            jogo.exibirEstado();
            }
    } else {
        std::cout << "\nNao foi possivel encontrar uma solucao." << std::endl;
    }

    return 0;
}
