/**
 * ============================================================
 * SISTEMA DE GERENCIAMENTO DE PRODUTOS (CRUD) EM C++
 * ============================================================
 * Demonstração de: Programação Orientada a Objetos (POO),
 *                 Manipulação de Arquivos, Vetores e
 *                 Lógica de Negócio em Console.
 * Autor: Inguerson Gomes
 * Curso: Análise e Desenvolvimento de Sistemas (ADS)
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>

using namespace std;

// Classe que representa um Produto
class Produto {
private:
    int id;
    string nome;
    string categoria;
    double preco;
    int estoque;

public:
    Produto(int _id, string _nome, string _categoria, double _preco, int _estoque)
        : id(_id), nome(_nome), categoria(_categoria), preco(_preco), estoque(_estoque) {}

    // Getters
    int getId() const { return id; }
    string getNome() const { return nome; }
    string getCategoria() const { return categoria; }
    double getPreco() const { return preco; }
    int getEstoque() const { return estoque; }

    // Setters
    void setNome(string n) { nome = n; }
    void setCategoria(string c) { categoria = c; }
    void setPreco(double p) { preco = p; }
    void setEstoque(int e) { estoque = e; }

    // Formata os dados para salvar no arquivo
    string toFileString() const {
        return to_string(id) + ";" + nome + ";" + categoria + ";" + 
               to_string(preco) + ";" + to_string(estoque);
    }

    // Exibe o produto em formato de linha de tabela
    void exibir() const {
        cout << "| " << setw(4) << id 
             << " | " << setw(20) << nome 
             << " | " << setw(15) << categoria 
             << " | R$ " << setw(8) << fixed << setprecision(2) << preco 
             << " | " << setw(7) << estoque << " |" << endl;
    }
};

// Gerenciador do Sistema
class Sistema {
private:
    vector<Produto> produtos;
    const string NOME_ARQUIVO = "produtos.txt";
    int proximoId;

    void carregarDados() {
        ifstream arquivo(NOME_ARQUIVO);
        if (!arquivo.is_open()) {
            proximoId = 1;
            return;
        }

        string linha;
        int maxId = 0;
        while (getline(arquivo, linha)) {
            if (linha.empty()) continue;
            
            // Parse manual do CSV (separador ;)
            size_t pos = 0;
            vector<string> tokens;
            string tempLinha = linha;
            while ((pos = tempLinha.find(";")) != string::npos) {
                tokens.push_back(tempLinha.substr(0, pos));
                tempLinha.erase(0, pos + 1);
            }
            tokens.push_back(tempLinha); // último token

            if (tokens.size() == 5) {
                try {
                    int id = stoi(tokens[0]);
                    produtos.emplace_back(id, tokens[1], tokens[2], stod(tokens[3]), stoi(tokens[4]));
                    if (id > maxId) maxId = id;
                } catch (...) { continue; }
            }
        }
        proximoId = maxId + 1;
        arquivo.close();
    }

    void salvarDados() {
        ofstream arquivo(NOME_ARQUIVO);
        for (const auto& p : produtos) {
            arquivo << p.toFileString() << endl;
        }
        arquivo.close();
    }

public:
    Sistema() { carregarDados(); }

    void adicionarProduto() {
        string nome, categoria;
        double preco;
        int estoque;

        cout << "\n--- ADICIONAR NOVO PRODUTO ---" << endl;
        cout << "Nome: "; cin.ignore(); getline(cin, nome);
        cout << "Categoria: "; getline(cin, categoria);
        cout << "Preço: R$ "; cin >> preco;
        cout << "Quantidade em Estoque: "; cin >> estoque;

        produtos.emplace_back(proximoId++, nome, categoria, preco, estoque);
        salvarDados();
        cout << "\n[SUCESSO] Produto cadastrado com ID: " << proximoId - 1 << endl;
    }

    void listarProdutos() {
        if (produtos.empty()) {
            cout << "\n[AVISO] Nenhum produto cadastrado." << endl;
            return;
        }

        cout << "\n" << string(66, '-') << endl;
        cout << "| " << setw(4) << "ID" 
             << " | " << setw(20) << "NOME" 
             << " | " << setw(15) << "CATEGORIA" 
             << " | " << setw(11) << "PREÇO" 
             << " | " << setw(7) << "ESTOQUE" << " |" << endl;
        cout << string(66, '-') << endl;

        for (const auto& p : produtos) {
            p.exibir();
        }
        cout << string(66, '-') << endl;
    }

    void atualizarProduto() {
        int id;
        cout << "\nDigite o ID do produto para atualizar: ";
        cin >> id;

        for (auto& p : produtos) {
            if (p.getId() == id) {
                string nome, categoria;
                double preco;
                int estoque;

                cout << "Novo Nome (atual: " << p.getNome() << "): "; cin.ignore(); getline(cin, nome);
                cout << "Nova Categoria (atual: " << p.getCategoria() << "): "; getline(cin, categoria);
                cout << "Novo Preço (atual: R$ " << p.getPreco() << "): "; cin >> preco;
                cout << "Novo Estoque (atual: " << p.getEstoque() << "): "; cin >> estoque;

                p.setNome(nome);
                p.setCategoria(categoria);
                p.setPreco(preco);
                p.setEstoque(estoque);

                salvarDados();
                cout << "\n[SUCESSO] Produto ID " << id << " atualizado." << endl;
                return;
            }
        }
        cout << "\n[ERRO] Produto com ID " << id << " não encontrado." << endl;
    }

    void excluirProduto() {
        int id;
        cout << "\nDigite o ID do produto para excluir: ";
        cin >> id;

        auto it = find_if(produtos.begin(), produtos.end(), [id](const Produto& p) {
            return p.getId() == id;
        });

        if (it != produtos.end()) {
            produtos.erase(it);
            salvarDados();
            cout << "\n[SUCESSO] Produto ID " << id << " removido." << endl;
        } else {
            cout << "\n[ERRO] Produto com ID " << id << " não encontrado." << endl;
        }
    }

    void buscarProduto() {
        string termo;
        cout << "\nDigite o nome ou categoria para buscar: ";
        cin.ignore(); getline(cin, termo);

        bool encontrado = false;
        for (const auto& p : produtos) {
            if (p.getNome().find(termo) != string::npos || p.getCategoria().find(termo) != string::npos) {
                if (!encontrado) {
                    cout << "\nResultados da busca por: '" << termo << "'" << endl;
                    encontrado = true;
                }
                p.exibir();
            }
        }
        if (!encontrado) cout << "\n[AVISO] Nenhum produto encontrado para: '" << termo << "'" << endl;
    }
};

void exibirMenu() {
    cout << "\n========================================" << endl;
    cout << "   SISTEMA DE ESTOQUE - INGUERSON ADS" << endl;
    cout << "========================================" << endl;
    cout << "1. Listar Produtos" << endl;
    cout << "2. Adicionar Produto" << endl;
    cout << "3. Atualizar Produto" << endl;
    cout << "4. Excluir Produto" << endl;
    cout << "5. Buscar Produto" << endl;
    cout << "0. Sair" << endl;
    cout << "Escolha uma opção: ";
}

int main() {
    Sistema sistema;
    int opcao;

    do {
        exibirMenu();
        if (!(cin >> opcao)) {
            cout << "\n[ERRO] Entrada inválida. Saindo..." << endl;
            break;
        }

        switch (opcao) {
            case 1: sistema.listarProdutos(); break;
            case 2: sistema.adicionarProduto(); break;
            case 3: sistema.atualizarProduto(); break;
            case 4: sistema.excluirProduto(); break;
            case 5: sistema.buscarProduto(); break;
            case 0: cout << "\nSaindo do sistema... Até logo!" << endl; break;
            default: cout << "\n[ERRO] Opção inválida!" << endl;
        }
    } while (opcao != 0);

    return 0;
}
