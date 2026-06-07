#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

class Conta {
private:
    int numero;
    string titular;
    double saldo;

public:
    Conta(int numero, string titular) {
        this->numero = numero;
        this->titular = titular;
        saldo = 0.0;
    }

    int getNumero() {
        return numero;
    }
    string getTitular() {
        return titular;
    }
    double getSaldo() {
        return saldo;
    }
    void depositar(double valor) {
        if (valor > 0) {
            saldo += valor;
            cout << "\nDeposito realizado!\n";
        } else {
            cout << "\nInsira um valor valido.\n";
        }
    }

    bool sacar(double valor) {
        if (valor <= saldo && valor > 0) {
            saldo -= valor;
            return true;
        }
        return false;
    }

    bool transferir(Conta &destino, double valor) {
        if (sacar(valor)) {
            destino.depositar(valor);
            return true;
        }
        return false;
    }

    void exibirDados() {
        cout << "\n========================";
        cout << "\nConta: " << numero;
        cout << "\nTitular: " << titular;
        cout << "\nSaldo: R$ " << fixed << setprecision(2) << saldo;
        cout << "\n========================\n";
    }
};

Conta* buscarConta(vector<Conta>& contas, int numero) {
    for (auto& conta : contas) {
        if (conta.getNumero() == numero) {
            return &conta;
        }
    }
    return nullptr;
}

int main() {
    vector<Conta> contas;
    int opcao;

    do {
        cout << "\n===== SISTEMA BANCARIO =====\n";
        cout << "1 - Criar Conta\n";
        cout << "2 - Depositar\n";
        cout << "3 - Sacar\n";
        cout << "4 - Transferir\n";
        cout << "5 - Consultar Conta\n";
        cout << "6 - Listar Contas\n";
        cout << "0 - Sair\n";
        cout << "\nOpcao: ";
        cin >> opcao;

        switch (opcao) {

        case 1: {
            int numero;
            string titular;

            cout << "\nNumero da conta: ";
            cin >> numero;

            cin.ignore();

            cout << "Nome do titular: ";
            getline(cin, titular);

            contas.push_back(Conta(numero, titular));

            cout << "\nConta criada com sucesso!\n";
            break;
        }

        case 2: {
            int numero;
            double valor;

            cout << "\nNumero da conta: ";
            cin >> numero;

            Conta* conta = buscarConta(contas, numero);

            if (conta) {
                cout << "Valor do deposito: ";
                cin >> valor;
                conta->depositar(valor);
            } else {
                cout << "\nConta nao encontrada.\n";
            }

            break;
        }

        case 3: {
            int numero;
            double valor;

            cout << "\nNumero da conta: ";
            cin >> numero;

            Conta* conta = buscarConta(contas, numero);

            if (conta) {
                cout << "Valor do saque: ";
                cin >> valor;

                if (conta->sacar(valor))
                    cout << "\nSaque realizado com sucesso!\n";
                else
                    cout << "\nSaldo insuficiente.\n";
            } else {
                cout << "\nConta nao encontrada.\n";
            }

            break;
        }

        case 4: {
            int origemNum, destinoNum;
            double valor;

            cout << "\nConta origem: ";
            cin >> origemNum;

            cout << "Conta destino: ";
            cin >> destinoNum;

            Conta* origem = buscarConta(contas, origemNum);
            Conta* destino = buscarConta(contas, destinoNum);

            if (origem && destino) {
                cout << "Valor da transferencia: ";
                cin >> valor;

                if (origem->transferir(*destino, valor))
                    cout << "\nTransferencia realizada!\n";
                else
                    cout << "\nSaldo insuficiente.\n";
            } else {
                cout << "\nConta invalida.\n";
            }

            break;
        }

        case 5: {
            int numero;

            cout << "\nNumero da conta: ";
            cin >> numero;

            Conta* conta = buscarConta(contas, numero);

            if (conta)
                conta->exibirDados();
            else
                cout << "\nConta nao encontrada.\n";

            break;
        }

        case 6: {
            if (contas.empty()) {
                cout << "\nNenhuma conta esta cadastrada.\n";
            } else {
                for (auto& conta : contas) {
                    conta.exibirDados();
                }
            }

            break;
        }

        case 0:
            cout << "\nEncerrando sistema...\n";
            break;

        default:
            cout << "\nOpcao invalida.\n";
        }

    } while (opcao != 0);

    return 0;
}