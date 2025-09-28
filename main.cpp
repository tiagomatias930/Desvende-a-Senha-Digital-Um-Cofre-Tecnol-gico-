/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: timatias <timatias@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/28 04:13:03 by timatias          #+#    #+#             */
/*   Updated: 2025/09/28 04:14:55 by timatias         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <string>

#define print(sms) std::cout << sms << std::endl

class User {
private:
    std::string senha;
    int tamanho;
    int tentativas;

public:
    // Construtor padrão
    User() : senha("1234"), tamanho(senha.length()), tentativas(3) {
        print("Construtor padrão chamado");
    }

    // Construtor com senha
    User(std::string senha) : senha(senha), tamanho(senha.length()), tentativas(3) {}

    // Valida se a senha tem entre 6 e 12 caracteres
    bool IsValid(const std::string& data) {
        return data.length() >= 6 && data.length() <= 12;
    }

    // Getters
    std::string getSenha() const { return senha; }
    int getTamanho() const { return tamanho; }
    int getTentativas() const { return tentativas; }

    // Setters
    void setSenha(const std::string& passe) {
        senha = passe;
        tamanho = passe.length();
    }

    // Reduz tentativas e retorna o novo valor
    int reduceTentativas(int i = 1) {
        tentativas -= i;
        return tentativas;
    }
};

int main() {
    std::string passe;
    int opcao = 0;
    User user;

    // Solicitar senha inicial
    std::cout << "Insira uma senha: ";
    std::getline(std::cin, passe); // Usa getline para capturar espaços
    if (!user.IsValid(passe)) {
        print("Erro: a senha deve ter entre 6 e 12 caracteres.");
        return 1;
    }
    user.setSenha(passe);
    print("Senha guardada com sucesso");

    bool status = true;
    while (status) {
        print("1 - Abrir o meu cofre\n2 - Alterar a senha\n3 - Sair");
        std::cout << "Escolha uma opção: ";
        if (!(std::cin >> opcao)) {
            print("Entrada inválida. Tente novamente.");
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        std::cin.ignore(); // Limpa o buffer

        if (opcao < 1 || opcao > 3) {
            print("Operação Inválida\nTente novamente");
            continue;
        }

        if (opcao == 1) {
            std::cout << "Digite a senha de confirmação: ";
            std::getline(std::cin, passe);
            if (!user.IsValid(passe)) {
                print("Erro: a senha deve ter entre 6 e 12 caracteres.");
                continue;
            }
            if (passe != user.getSenha()) {
                if (user.reduceTentativas() <= 0) {
                    print("Cofre bloqueado");
                    break;
                }
                else
                    print("Senha incorreta. Tente novamente.");
                continue;
            }
            print("Senha correta");
            print("O cofre está agora aberto");
        }
        else if (opcao == 2) {
            std::cout << "Insira a senha atual: ";
            std::getline(std::cin, passe);
            if (!user.IsValid(passe)) {
                print("Erro: a senha deve ter entre 6 e 12 caracteres.");
                continue;
            }
            if (passe != user.getSenha()) {
                print("Senha incorreta. Tente novamente.");
                if (user.reduceTentativas() <= 0) {
                    print("Cofre bloqueado");
                    break;
                }
                continue;
            }
            std::cout << "Insira a nova senha: ";
            std::getline(std::cin, passe);
            if (!user.IsValid(passe)) {
                print("Erro: a nova senha deve ter entre 6 e 12 caracteres.");
                continue;
            }
            user.setSenha(passe);
            print("Senha Alterada com sucesso");
        }
        else if (opcao == 3) {
            print("Saindo do cofre");
            status = false;
        }
    }

    return 0;
}