# Sistema de Gerenciamento de Estoque em C++

Um sistema de console robusto para gerenciamento de produtos (CRUD), demonstrando conceitos avançados de **Programação Orientada a Objetos (POO)** e **persistência de dados** em arquivos de texto.

## Funcionalidades

- **Create**: Adicionar novos produtos com ID auto-incremento.
- **Read**: Listar todos os produtos em formato de tabela organizada.
- **Update**: Atualizar dados de produtos existentes buscando por ID.
- **Delete**: Remover produtos do sistema.
- **Search**: Buscar produtos por nome ou categoria.
- **Persistência**: Todos os dados são salvos automaticamente em `produtos.txt`.

## Conceitos Técnicos

Este projeto demonstra o uso de:
- **Classes e Objetos**: Encapsulamento de dados e métodos.
- **STL (Standard Template Library)**: Uso de `std::vector` para gerenciamento dinâmico e `std::algorithm` para buscas.
- **Manipulação de Arquivos**: Uso de `fstream` (ifstream/ofstream) para leitura e escrita.
- **Formatação de Saída**: Uso de `iomanip` para criar tabelas no console.
- **Tratamento de Strings**: Parse de dados CSV para carregar o estado do sistema.

## Como Executar

```bash
# Compilar
g++ -o sistema main.cpp -std=c++17

# Executar
./sistema
```

## Autor

**Inguerson Gomes** — Desenvolvedor Fullstack | ADS
