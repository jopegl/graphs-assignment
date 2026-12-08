// Responsável: P4
#include "experimentos/Consolidacao.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

namespace
{

    struct Coluna
    {
        int ordem;   // 0 = guloso, 1 = randomizado, 2 = reativo
        double alfa; // só no randomizado
        bool operator<(const Coluna &o) const
        {
            return ordem != o.ordem ? ordem < o.ordem : alfa < o.alfa;
        }
    };

    struct Execucoes
    {
        vector<int> valores;   // melhor valor de cada execução (semente)
        vector<double> tempos; // tempo de cada execução
    };

    // Valores calculados de uma instância
    struct Linha
    {
        string instancia;
        optional<int> literatura;
        int best = 0;
        vector<optional<double>> melhor; // por coluna: melhor das execuções
        vector<optional<double>> media;  // por coluna: média das execuções
        vector<optional<double>> tempo;  // por coluna: tempo médio
    };

    string semExtensao(string nome)
    {
        if (nome.size() > 4 && nome.compare(nome.size() - 4, 4, ".txt") == 0)
            nome.resize(nome.size() - 4);
        return nome;
    }

    vector<string> separar(const string &linha, char separador)
    {
        vector<string> campos;
        string campo;
        istringstream entrada(linha);
        while (getline(entrada, campo, separador))
        {
            // tira aspas e espaços nas pontas
            while (!campo.empty() && (campo.back() == '\r' || campo.back() == ' '))
                campo.pop_back();
            if (campo.size() >= 2 && campo.front() == '"' && campo.back() == '"')
                campo = campo.substr(1, campo.size() - 2);
            campos.push_back(campo);
        }
        if (!linha.empty() && linha.back() == separador)
            campos.push_back("");
        return campos;
    }

    // Lê "instancia;max". Linhas vazias, comentários (#) e o cabeçalho são ignorados.
    map<string, int> lerReferencia(const filesystem::path &caminho)
    {
        map<string, int> ref;
        ifstream arquivo(caminho);
        if (!arquivo)
        {
            cerr << "AVISO: referencia nao encontrada em " << caminho.string()
                 << " (coluna Literatura ficara vazia)\n";
            return ref;
        }
        string linha;
        while (getline(arquivo, linha))
        {
            if (linha.empty() || linha[0] == '#')
                continue;
            replace(linha.begin(), linha.end(), ',', ';');
            const vector<string> campos = separar(linha, ';');
            if (campos.size() < 2 || campos[0] == "instancia" || campos[1].empty())
                continue;
            ref[semExtensao(campos[0])] = static_cast<int>(stod(campos[1]));
        }
        return ref;
    }

    string cabecalhoColuna(const Coluna &c)
    {
        if (c.ordem == 0)
            return "Guloso";
        if (c.ordem == 2)
            return "Reativo";
        ostringstream s;
        s << "Rand. alfa=" << c.alfa;
        return s.str();
    }

    string numero(optional<double> x, int casas, char separadorDecimal)
    {
        if (!x)
            return "";
        ostringstream s;
        s << fixed << setprecision(casas) << *x;
        string texto = s.str();
        if (separadorDecimal != '.')
            replace(texto.begin(), texto.end(), '.', separadorDecimal);
        return texto;
    }

    string celulaDesvio(optional<double> x, bool negrito)
    {
        if (!x)
            return "";
        const string texto = numero(x, 2, ',') + " \\%";
        return (negrito || fabs(*x) < 1e-9) ? "\\textbf{" + texto + "}" : texto;
    }

    double desvio(int best, double z)
    {
        return (best - z) / best * 100.0;
    }

    string escaparLatex(string texto)
    {
        string saida;
        for (char c : texto)
        {
            if (c == '_')
                saida += "\\_";
            else
                saida += c;
        }
        return saida;
    }
}

int Consolidacao::gerar(const ConfigConsolidacao &config)
{
    ifstream arquivo(config.csv);
    if (!arquivo)
    {
        cerr << "Arquivo nao encontrado: " << config.csv.string() << '\n';
        return 1;
    }

    // ---------- leitura do CSV ----------
    string linha;
    getline(arquivo, linha);
    const vector<string> cabecalho = separar(linha, ',');
    map<string, size_t> indice;
    for (size_t i = 0; i < cabecalho.size(); i++)
        indice[cabecalho[i]] = i;
    for (const char *nome : {"instancia", "algoritmo", "alfa", "tempo_s", "melhor_valor", "viavel"})
        if (!indice.count(nome))
        {
            cerr << "Coluna " << nome << " ausente em " << config.csv.string() << '\n';
            return 1;
        }

    map<string, map<Coluna, Execucoes>> dados; // instância -> coluna -> execuções
    vector<Coluna> colunas;                    // colunas encontradas
    int inviaveis = 0;
    while (getline(arquivo, linha))
    {
        if (linha.empty())
            continue;
        const vector<string> c = separar(linha, ',');
        if (c.size() < cabecalho.size())
            continue;
        if (c[indice["viavel"]] != "1")
        {
            inviaveis++; // a especificação só aceita soluções aprovadas pelo verificador
            continue;
        }
        const string alg = c[indice["algoritmo"]];
        Coluna col{alg == "guloso" ? 0 : (alg == "randomizado" ? 1 : 2), 0.0};
        if (col.ordem == 1)
            col.alfa = round(stod(c[indice["alfa"]]) * 1e6) / 1e6;
        Execucoes &e = dados[semExtensao(c[indice["instancia"]])][col];
        e.valores.push_back(stoi(c[indice["melhor_valor"]]));
        e.tempos.push_back(stod(c[indice["tempo_s"]]));
        if (find_if(colunas.begin(), colunas.end(), [&](const Coluna &x)
                    { return !(x < col) && !(col < x); }) == colunas.end())
            colunas.push_back(col);
    }
    sort(colunas.begin(), colunas.end());
    if (dados.empty())
    {
        cerr << "Nenhuma execucao viavel em " << config.csv.string() << '\n';
        return 1;
    }

    const map<string, int> ref = lerReferencia(config.referencia);

    // ---------- cálculo ----------
    vector<Linha> linhas;
    for (const auto &[inst, porColuna] : dados)
    {
        Linha l;
        l.instancia = inst;
        if (ref.count(inst))
            l.literatura = ref.at(inst);
        l.best = l.literatura.value_or(0);
        for (const Coluna &col : colunas)
        {
            auto it = porColuna.find(col);
            if (it == porColuna.end())
            {
                l.melhor.push_back(nullopt);
                l.media.push_back(nullopt);
                l.tempo.push_back(nullopt);
                continue;
            }
            const Execucoes &e = it->second;
            if (static_cast<int>(e.valores.size()) != config.sementesEsperadas)
                cerr << "AVISO: " << inst << " " << cabecalhoColuna(col) << " tem "
                     << e.valores.size() << " execucoes (esperado "
                     << config.sementesEsperadas << ")\n";
            const int maior = *max_element(e.valores.begin(), e.valores.end());
            double soma = 0, somaT = 0;
            for (int v : e.valores)
                soma += v;
            for (double t : e.tempos)
                somaT += t;
            l.melhor.push_back(maior);
            l.media.push_back(soma / e.valores.size());
            l.tempo.push_back(somaT / e.tempos.size());
            l.best = max(l.best, maior);
        }
        linhas.push_back(l);
    }

    // ---------- desvios e médias por coluna ----------
    auto calcularDesvios = [&](bool usarMedia)
    {
        vector<vector<optional<double>>> dev;
        for (const Linha &l : linhas)
        {
            vector<optional<double>> d;
            d.push_back(l.literatura ? optional<double>(desvio(l.best, *l.literatura)) : nullopt);
            for (size_t j = 0; j < colunas.size(); j++)
            {
                const optional<double> z = usarMedia ? l.media[j] : l.melhor[j];
                d.push_back(z ? optional<double>(desvio(l.best, *z)) : nullopt);
            }
            dev.push_back(d);
        }
        return dev;
    };
    auto mediaColunas = [&](const vector<vector<optional<double>>> &dev)
    {
        vector<optional<double>> m(colunas.size() + 1);
        for (size_t j = 0; j < m.size(); j++)
        {
            double soma = 0;
            int n = 0;
            for (const auto &d : dev)
                if (d[j])
                {
                    soma += *d[j];
                    n++;
                }
            if (n > 0)
                m[j] = soma / n;
        }
        return m;
    };
    const auto devMelhor = calcularDesvios(false);
    const auto devMedia = calcularDesvios(true);
    const auto medDevMelhor = mediaColunas(devMelhor);
    const auto medDevMedia = mediaColunas(devMedia);

    // ---------- arquivos CSV (abrem na planilha) ----------
    filesystem::create_directories(config.pastaSaida);
    string cab = "instancia,best,literatura";
    for (const Coluna &col : colunas)
        cab += "," + cabecalhoColuna(col);

    auto escreverValores = [&](const string &nome, bool usarMedia)
    {
        ofstream f(config.pastaSaida / nome);
        f << cab << '\n';
        for (const Linha &l : linhas)
        {
            f << l.instancia << ',' << l.best << ','
              << (l.literatura ? to_string(*l.literatura) : "");
            for (size_t j = 0; j < colunas.size(); j++)
                f << ',' << numero(usarMedia ? l.media[j] : l.melhor[j], usarMedia ? 2 : 0, '.');
            f << '\n';
        }
    };
    auto escreverDesvios = [&](const string &nome, const vector<vector<optional<double>>> &dev,
                               const vector<optional<double>> &medias)
    {
        ofstream f(config.pastaSaida / nome);
        f << cab << '\n';
        for (size_t i = 0; i < linhas.size(); i++)
        {
            f << linhas[i].instancia << ',' << linhas[i].best;
            for (const auto &x : dev[i])
                f << ',' << numero(x, 2, '.');
            f << '\n';
        }
        f << "Media,";
        for (const auto &x : medias)
            f << ',' << numero(x, 2, '.');
        f << '\n';
    };
    escreverValores("valores_melhor.csv", false);
    escreverValores("valores_media.csv", true);
    escreverDesvios("desvio_melhor.csv", devMelhor, medDevMelhor);
    escreverDesvios("desvio_media.csv", devMedia, medDevMedia);
    {
        ofstream f(config.pastaSaida / "tempo_medio.csv");
        string cabT = "instancia";
        for (const Coluna &col : colunas)
            cabT += "," + cabecalhoColuna(col);
        f << cabT << '\n';
        for (const Linha &l : linhas)
        {
            f << l.instancia;
            for (const auto &t : l.tempo)
                f << ',' << numero(t, 4, '.');
            f << '\n';
        }
    }

    // ---------- linhas em LaTeX (vírgula decimal, como a planilha) ----------
    ofstream tex(config.pastaSaida / "tabelas.tex");
    tex << "% Colunas: Instancia & best & Literatura";
    for (const Coluna &col : colunas)
        tex << " & " << cabecalhoColuna(col);
    tex << "\n";
    auto linhaTex = [&](const string &nome, const string &best, const vector<string> &celulas)
    {
        tex << escaparLatex(nome) << " & " << best;
        for (const string &c : celulas)
            tex << " & " << (c.empty() ? "--" : c);
        tex << " \\\\\n";
    };

    for (bool usarMedia : {false, true})
    {
        tex << "\n% Tabela 1" << (usarMedia ? "b" : "a") << ": "
            << (usarMedia ? "media das 10 execucoes" : "melhor solucao das 10 execucoes") << '\n';
        for (const Linha &l : linhas)
        {
            auto negritoSeBest = [&](optional<double> v, int casas)
            {
                const string t = numero(v, casas, ',');
                return (v && fabs(*v - l.best) < 1e-9) ? "\\textbf{" + t + "}" : t;
            };
            vector<string> cel{l.literatura ? negritoSeBest(double(*l.literatura), 0) : ""};
            for (size_t j = 0; j < colunas.size(); j++)
                cel.push_back(negritoSeBest(usarMedia ? l.media[j] : l.melhor[j], usarMedia ? 1 : 0));
            linhaTex(l.instancia, to_string(l.best), cel);
        }
    }
    for (bool usarMedia : {false, true})
    {
        const auto &dev = usarMedia ? devMedia : devMelhor;
        const auto &med = usarMedia ? medDevMedia : medDevMelhor;
        tex << "\n% Tabela " << (usarMedia ? 3 : 2) << ": desvio percentual "
            << (usarMedia ? "da media" : "da melhor solucao") << " em relacao ao best\n";
        for (size_t i = 0; i < linhas.size(); i++)
        {
            vector<string> cel;
            for (const auto &x : dev[i])
                cel.push_back(celulaDesvio(x, false));
            linhaTex(linhas[i].instancia, to_string(linhas[i].best), cel);
        }
        tex << "\\hline\n";
        vector<string> cel;
        for (const auto &x : med)
            cel.push_back(celulaDesvio(x, true));
        linhaTex("\\textbf{Média}", "", cel);
    }
    tex << "\n% Tabela 4: tempo medio (s) das 10 execucoes (sem as colunas best e Literatura)\n";
    for (const Linha &l : linhas)
    {
        tex << escaparLatex(l.instancia);
        for (const auto &t : l.tempo)
            tex << " & " << (t ? numero(t, 4, ',') : "--");
        tex << " \\\\\n";
    }

    // ---------- resumo na tela ----------
    if (inviaveis > 0)
        cout << "AVISO: " << inviaveis << " execucoes reprovadas pelo verificador foram descartadas\n";
    int semRef = 0;
    for (const Linha &l : linhas)
        if (!l.literatura)
            semRef++;
    if (semRef > 0)
        cout << semRef << " instancia(s) sem valor da literatura (coluna Literatura vazia)\n";
    cout << '\n'
         << linhas.size() << " instancias. Desvio medio (%) em relacao ao best:\n";
    cout << "  Literatura: melhor " << numero(medDevMelhor[0], 2, ',') << '\n';
    for (size_t j = 0; j < colunas.size(); j++)
        cout << "  " << cabecalhoColuna(colunas[j]) << ": melhor "
             << numero(medDevMelhor[j + 1], 2, ',') << " / media "
             << numero(medDevMedia[j + 1], 2, ',') << '\n';
    cout << "Tabelas salvas em " << config.pastaSaida.string() << "/\n";
    return 0;
}