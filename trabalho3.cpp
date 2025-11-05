#include <ilcplex/ilocplex.h>
#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

ILOSTLBEGIN

struct InstanceData {
    // Dados da instância
    // ni = número de instalações
    // nj = número de clientes
    // c  = custo fixo de abrir uma instalação
    // Q  = capacidade de cada instalação
    // NL = número de ligações possíveis (i,j)
    int ni, nj, c, Q, NL;
    vector<int> i_list, j_list;
    vector<double> g, p;
};


InstanceData readInstance(const char* filename) {
    InstanceData data;
    ifstream in(filename);

    if (!in) {
        throw runtime_error("Erro ao abrir o arquivo de instância!");
    }

    in >> data.ni >> data.nj >> data.c >> data.Q >> data.NL;

    data.i_list.resize(data.NL);
    data.j_list.resize(data.NL);
    data.g.resize(data.NL);
    data.p.resize(data.NL);

    for (int k = 0; k < data.NL; k++) {
        in >> data.i_list[k] >> data.j_list[k] >> data.g[k] >> data.p[k];
        data.i_list[k]--;
        data.j_list[k]--;
    }

    in.close();
    return data;
}

void buildModel(IloEnv& env, IloModel& model, const InstanceData& data,
                IloArray<IloBoolVarArray>& x, IloBoolVarArray& y) {
    
    int ni = data.ni, nj = data.nj, NL = data.NL;

    
    x = IloArray<IloBoolVarArray>(env, ni);
    for (int i = 0; i < ni; i++)
        x[i] = IloBoolVarArray(env, nj);

    y = IloBoolVarArray(env, ni);

    // Função objetivo
    IloExpr obj(env);
    for (int i = 0; i < ni; i++)
        obj += data.c * y[i];
    for (int k = 0; k < NL; k++)
        obj += data.g[k] * x[data.i_list[k]][data.j_list[k]];

    model.add(IloMinimize(env, obj));
    obj.end();

    // Restrição: cada cliente deve ser atendido por exatamente uma instalação
    for (int j = 0; j < nj; j++) {
        IloExpr sum(env);
        for (int k = 0; k < NL; k++)
            if (data.j_list[k] == j)
                sum += x[data.i_list[k]][j];
        model.add(sum == 1);
        sum.end();
    }

    // Restrição: x_ij <= y_i
    for (int k = 0; k < NL; k++)
        model.add(x[data.i_list[k]][data.j_list[k]] <= y[data.i_list[k]]);

    // Restrição de capacidade
    for (int i = 0; i < ni; i++) {
        IloExpr sum(env);
        for (int k = 0; k < NL; k++)
            if (data.i_list[k] == i)
                sum += data.p[k] * x[data.i_list[k]][data.j_list[k]];
        model.add(sum <= data.Q * y[i]);
        sum.end();
    }
}


void solveModel(IloEnv& env, IloModel& model,
                const InstanceData& data,
                IloArray<IloBoolVarArray>& x, IloBoolVarArray& y) {
    IloCplex cplex(model);

    if (!cplex.solve()) {
        cout << "Nenhuma solução encontrada." << endl;
        return;
    }

    cout << "Status: " << cplex.getStatus() << endl;
    cout << "Custo mínimo: " << cplex.getObjValue() << endl;

    // Instalações abertas
    for (int i = 0; i < data.ni; i++) {
        if (cplex.getValue(y[i]) > 0.5)
            cout << "Instalação " << i + 1 << " aberta." << endl;
    }

    // Atribuição cliente → instalação
    for (int k = 0; k < data.NL; k++) {
        if (cplex.getValue(x[data.i_list[k]][data.j_list[k]]) > 0.5)
            cout << "Cliente " << data.j_list[k] + 1
                 << " atendido por instalação " << data.i_list[k] + 1 << endl;
    }
}


int main(int argc, char** argv) {
    if (argc < 2) {
        cout << "Uso: ./trabalo3 <arquivo_instancia.txt>" << endl;
        return 1;
    }

    IloEnv env;
    try {
        InstanceData data = readInstance(argv[1]);

        IloModel model(env);
        IloArray<IloBoolVarArray> x(env);
        IloBoolVarArray y(env);

        buildModel(env, model, data, x, y);
        solveModel(env, model, data, x, y);

    } catch (IloException& e) {
        cerr << "Erro CPLEX: " << e.getMessage() << endl;
    } catch (exception& e) {
        cerr << "Erro: " << e.what() << endl;
    } catch (...) {
        cerr << "Erro desconhecido." << endl;
    }

    env.end();
    return 0;
}