#include "Historico.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>

// Adicionar registro ao histórico
void Historico::adicionarRegistro(const RegistroTreino& registro) {
    registros.push_back(registro);
}

// Exibir histórico completo
void Historico::exibirHistorico() const {
    std::cout << "=== HISTÓRICO DE TREINOS ===" << std::endl;
    for (const auto& reg : registros) {
        std::cout << "Data: " << reg.dataHora << std::endl;
        std::cout << "Ficha: " << reg.nomeFicha << " (ID: " << reg.idFicha << ")" << std::endl;
        std::cout << "Tempo total: " << std::fixed << std::setprecision(2) << reg.tempoTotal << " minutos" << std::endl;
        std::cout << "Calorias totais: " << std::fixed << std::setprecision(2) << reg.caloriasTotal << " cal" << std::endl;
        std::cout << "-------------------------" << std::endl;
    }
}

// Getter de registros
const std::vector<RegistroTreino>& Historico::getRegistros() const {
    return registros;
}

// Carregar histórico do arquivo
void Historico::carregarDeArquivo() {
    std::ifstream arquivo("historico.txt");
    if (!arquivo.is_open()) {
        return; // Arquivo não existe, não há histórico para carregar
    }

    std::string linha;
    while (std::getline(arquivo, linha)) {
        std::stringstream ss(linha);
        std::string token;

        RegistroTreino reg;

        // Formato: DATA;ID_FICHA;NOME_FICHA;TEMPO_TOTAL;CALORIAS_TOTAL
        std::getline(ss, reg.dataHora, ';');
        std::getline(ss, token, ';');
        reg.idFicha = std::stoi(token);
        std::getline(ss, reg.nomeFicha, ';');
        std::getline(ss, token, ';');
        reg.tempoTotal = std::stod(token);
        std::getline(ss, token, ';');
        reg.caloriasTotal = std::stod(token);

        registros.push_back(reg);
    }

    arquivo.close();
}

// Salvar histórico no arquivo
void Historico::salvarEmArquivo() const {
    std::ofstream arquivo("historico.txt");
    if (!arquivo.is_open()) {
        std::cerr << "Erro ao salvar histórico!" << std::endl;
        return;
    }

    for (const auto& reg : registros) {
        arquivo << reg.dataHora << ";"
                << reg.idFicha << ";"
                << reg.nomeFicha << ";"
                << std::fixed << std::setprecision(2) << reg.tempoTotal << ";"
                << reg.caloriasTotal << std::endl;
    }

    arquivo.close();
}