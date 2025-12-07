#include "Sistema.h"
#include "Cardio.h"
#include "Forca.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <sstream>

Sistema::Sistema() {
    carregarDados();
}

Sistema::~Sistema() {
    salvarDados();
    
    // Deletar ponteiros de exercicios
    for (auto ex : exercicios) {
        delete ex;
    }
    
    // Deletar ponteiros de fichas
    for (auto ficha : fichas) {
        delete ficha;
    }
}

// Carregar dados dos arquivos
void Sistema::carregarDados() {
    // Carregar exercicios.txt
    std::ifstream arquivoExercicios("exercicios.txt");
    if (arquivoExercicios.is_open()) {
        std::string linha;
        while (std::getline(arquivoExercicios, linha)) {
            std::stringstream ss(linha);
            std::string token;

            // Primeiro campo: tipo (1=Cardio, 2=Força)
            std::getline(ss, token, ';');
            int tipo = std::stoi(token);

            // ID
            std::getline(ss, token, ';');
            int id = std::stoi(token);

            // Nome
            std::string nome;
            std::getline(ss, nome, ';');

            if (tipo == 1) { // Cardio
                // Duração
                std::getline(ss, token, ';');
                int duracao = std::stoi(token);

                // Calorias por minuto
                std::getline(ss, token, ';');
                double caloriasPorMinuto = std::stod(token);

                // Status
                std::getline(ss, token, ';');
                bool ativo = std::stoi(token) == 1;

                exercicios.push_back(new Cardio(id, nome, ativo, duracao, caloriasPorMinuto));
            } else if (tipo == 2) { // Força
                // Carga
                std::getline(ss, token, ';');
                double carga = std::stod(token);

                // Séries
                std::getline(ss, token, ';');
                int series = std::stoi(token);

                // Repetições
                std::getline(ss, token, ';');
                int repeticoes = std::stoi(token);

                // Descanso
                std::getline(ss, token, ';');
                int descanso = std::stoi(token);

                // Status
                std::getline(ss, token, ';');
                bool ativo = std::stoi(token) == 1;

                exercicios.push_back(new Forca(id, nome, ativo, carga, series, repeticoes, descanso));
            }
        }
        arquivoExercicios.close();
    }

    // Carregar fichas.txt
    std::ifstream arquivoFichas("fichas.txt");
    if (arquivoFichas.is_open()) {
        std::string linha;
        while (std::getline(arquivoFichas, linha)) {
            std::stringstream ss(linha);
            std::string token;

            // ID da ficha
            std::getline(ss, token, ';');
            int idFicha = std::stoi(token);

            // Nome da ficha
            std::string nomeFicha;
            std::getline(ss, nomeFicha, ';');

            Ficha* ficha = new Ficha(idFicha, nomeFicha);

            // Total de exercícios
            std::getline(ss, token, ';');
            int totalExercicios = std::stoi(token);

            // IDs dos exercícios
            for (int i = 0; i < totalExercicios; i++) {
                std::getline(ss, token, ';');
                int idExercicio = std::stoi(token);
                Exercicio* ex = buscarExercicioPorId(idExercicio);
                if (ex != nullptr) {
                    ficha->adicionarExercicio(ex);
                }
            }

            fichas.push_back(ficha);
        }
        arquivoFichas.close();
    }

    historico.carregarDeArquivo();
}

// Salvar dados nos arquivos
void Sistema::salvarDados() {
    // Salvar exercicios.txt
    std::ofstream arquivoExercicios("exercicios.txt");
    if (arquivoExercicios.is_open()) {
        for (const auto& ex : exercicios) {
            if (ex->getTipo() == 1) { // Cardio
                Cardio* cardio = dynamic_cast<Cardio*>(ex);
                arquivoExercicios << 1 << ";"
                                  << ex->getId() << ";"
                                  << ex->getNome() << ";"
                                  << cardio->getDuracao() << ";"
                                  << cardio->getCaloriasPorMinuto() << ";"
                                  << (ex->isAtivo() ? 1 : 0) << std::endl;
            } else if (ex->getTipo() == 2) { // Força
                Forca* forca = dynamic_cast<Forca*>(ex);
                arquivoExercicios << 2 << ";"
                                  << ex->getId() << ";"
                                  << ex->getNome() << ";"
                                  << forca->getCarga() << ";"
                                  << forca->getSeries() << ";"
                                  << forca->getRepeticoes() << ";"
                                  << forca->getTempoDescanso() << ";"
                                  << (ex->isAtivo() ? 1 : 0) << std::endl;
            }
        }
        arquivoExercicios.close();
    }

    // Salvar fichas.txt
    std::ofstream arquivoFichas("fichas.txt");
    if (arquivoFichas.is_open()) {
        for (const auto& ficha : fichas) {
            arquivoFichas << ficha->getId() << ";"
                          << ficha->getNome() << ";"
                          << ficha->getExercicios().size();
            for (const auto& ex : ficha->getExercicios()) {
                arquivoFichas << ";" << ex->getId();
            }
            arquivoFichas << std::endl;
        }
        arquivoFichas.close();
    }

    historico.salvarEmArquivo();
}

// Buscar exercício por ID
Exercicio* Sistema::buscarExercicioPorId(int id) {
    for (auto ex : exercicios) {
        if (ex->getId() == id) {
            return ex;
        }
    }
    return nullptr;
}

// Buscar ficha por ID
Ficha* Sistema::buscarFichaPorId(int id) {
    for (auto ficha : fichas) {
        if (ficha->getId() == id) {
            return ficha;
        }
    }
    return nullptr;
}

// Cadastrar novo exercício
void Sistema::cadastrarExercicio() {
    limparTela();
    std::cout << "--- CADASTRO DE EXERCÍCIO ---" << std::endl;
    std::cout << "1. Cardio" << std::endl;
    std::cout << "2. Força" << std::endl;
    std::cout << "Opção: ";
    int tipo;
    std::cin >> tipo;
    std::cin.ignore();

    std::string nome;
    std::cout << "Nome: ";
    std::getline(std::cin, nome);

    if (tipo == 1) {
        int duracao;
        double caloriasPorMinuto;
        std::cout << "Duração (minutos): ";
        std::cin >> duracao;
        std::cout << "Calorias por minuto: ";
        std::cin >> caloriasPorMinuto;
        exercicios.push_back(new Cardio(nome, duracao, caloriasPorMinuto));
        std::cout << "Exercício de cardio cadastrado com ID " << exercicios.back()->getId() << std::endl;
    } else if (tipo == 2) {
        double carga;
        int series, repeticoes, descanso;
        std::cout << "Carga (kg): ";
        std::cin >> carga;
        std::cout << "Séries: ";
        std::cin >> series;
        std::cout << "Repetições: ";
        std::cin >> repeticoes;
        std::cout << "Descanso (segundos): ";
        std::cin >> descanso;
        exercicios.push_back(new Forca(nome, carga, series, repeticoes, descanso));
        std::cout << "Exercício de força cadastrado com ID " << exercicios.back()->getId() << std::endl;
    } else {
        std::cout << "Tipo inválido!" << std::endl;
    }
    pausar();
}

// Listar exercícios ativos
void Sistema::listarExercicios() {
    limparTela();
    std::cout << "--- EXERCÍCIOS ATIVOS ---" << std::endl;
    bool encontrou = false;
    for (const auto& ex : exercicios) {
        if (ex->isAtivo()) {
            ex->exibirDetalhes();
            std::cout << std::endl;
            encontrou = true;
        }
    }
    if (!encontrou) {
        std::cout << "Nenhum exercício ativo encontrado." << std::endl;
    }
    pausar();
}

// Desativar exercício
void Sistema::excluirExercicio() {
    limparTela();
    std::cout << "--- EXCLUIR (DESATIVAR) EXERCÍCIO ---" << std::endl;
    std::cout << "ID do exercício: ";
    int id;
    std::cin >> id;

    Exercicio* ex = buscarExercicioPorId(id);
    if (ex != nullptr) {
        ex->desativar();
        std::cout << "Exercício desativado com sucesso!" << std::endl;
    } else {
        std::cout << "Exercício não encontrado!" << std::endl;
    }
    pausar();
}

// Criar nova ficha
void Sistema::criarFicha() {
    limparTela();
    std::cout << "--- CRIAR NOVA FICHA ---" << std::endl;
    std::string nome;
    std::cout << "Nome da ficha: ";
    std::cin.ignore();
    std::getline(std::cin, nome);

    fichas.push_back(new Ficha(nome));
    std::cout << "Ficha criada com ID " << fichas.back()->getId() << std::endl;
    pausar();
}

// Adicionar exercício à ficha
void Sistema::adicionarExercicioFicha() {
    limparTela();
    std::cout << "--- ADICIONAR EXERCÍCIO NA FICHA ---" << std::endl;
    
    // Listar fichas
    std::cout << "Fichas disponíveis:" << std::endl;
    for (const auto& ficha : fichas) {
        std::cout << "ID: " << ficha->getId() << " - " << ficha->getNome() << std::endl;
    }
    
    int idFicha;
    std::cout << "ID da ficha: ";
    std::cin >> idFicha;
    
    Ficha* ficha = buscarFichaPorId(idFicha);
    if (ficha == nullptr) {
        std::cout << "Ficha não encontrada!" << std::endl;
        pausar();
        return;
    }
    
    // Listar exercícios ativos
    std::cout << "Exercícios ativos:" << std::endl;
    for (const auto& ex : exercicios) {
        if (ex->isAtivo()) {
            std::cout << "ID: " << ex->getId() << " - " << ex->getNome() << std::endl;
        }
    }
    
    int idExercicio;
    std::cout << "ID do exercício: ";
    std::cin >> idExercicio;
    
    Exercicio* ex = buscarExercicioPorId(idExercicio);
    if (ex == nullptr) {
        std::cout << "Exercício não encontrado!" << std::endl;
    } else if (!ex->isAtivo()) {
        std::cout << "Exercício inativo não pode ser adicionado!" << std::endl;
    } else {
        ficha->adicionarExercicio(ex);
        std::cout << "Exercício adicionado com sucesso!" << std::endl;
    }
    pausar();
}

// Listar todas as fichas
void Sistema::listarFichas() {
    limparTela();
    std::cout << "--- FICHAS DE TREINO ---" << std::endl;
    for (const auto& ficha : fichas) {
        ficha->exibirFicha();
        std::cout << std::endl;
    }
    pausar();
}

// Registrar treino realizado
void Sistema::registrarTreino() {
    limparTela();
    std::cout << "--- REGISTRAR TREINO ---" << std::endl;
    
    if (fichas.empty()) {
        std::cout << "Não há fichas cadastradas!" << std::endl;
        pausar();
        return;
    }
    
    // Listar fichas
    for (const auto& ficha : fichas) {
        std::cout << "ID: " << ficha->getId() << " - " << ficha->getNome() << std::endl;
    }
    
    int idFicha;
    std::cout << "ID da ficha realizada: ";
    std::cin >> idFicha;
    
    Ficha* ficha = buscarFichaPorId(idFicha);
    if (ficha == nullptr) {
        std::cout << "Ficha não encontrada!" << std::endl;
        pausar();
        return;
    }
    
    RegistroTreino reg;
    reg.dataHora = getDataHoraAtual();
    reg.idFicha = ficha->getId();
    reg.nomeFicha = ficha->getNome();
    reg.tempoTotal = ficha->calcularTempoTotal();
    reg.caloriasTotal = ficha->calcularCaloriasTotais();
    
    historico.adicionarRegistro(reg);
    std::cout << "Treino registrado com sucesso!" << std::endl;
    pausar();
}

// Exibir histórico de treinos
void Sistema::exibirHistorico() {
    limparTela();
    historico.exibirHistorico();
    pausar();
}