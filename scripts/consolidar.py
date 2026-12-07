import argparse
import csv
import os
import sys
from collections import defaultdict
from statistics import mean

SEMENTES_ESPERADAS = 10


def nome_instancia(texto):
    """'V0030_d10.txt' e 'V0030_d10' viram 'V0030_d10'."""
    base = os.path.basename(texto.strip())
    return base[:-4] if base.endswith(".txt") else base


def ler_execucoes(caminho):
    """Agrupa as execuções por (instância, coluna). Descarta e avisa as inviáveis."""
    grupos = defaultdict(list)          # (inst, coluna) -> [(valor, tempo, semente)]
    alfas = set()
    inviaveis = []
    with open(caminho, newline="", encoding="utf-8") as f:
        for linha in csv.DictReader(f):
            inst = nome_instancia(linha["instancia"])
            alg = linha["algoritmo"]
            if alg == "randomizado":
                alfa = round(float(linha["alfa"]), 6)
                alfas.add(alfa)
                coluna = ("randomizado", alfa)
            else:
                coluna = (alg, None)
            if linha["viavel"].strip() not in ("1", "true", "True", "sim"):
                inviaveis.append((inst, alg, linha["semente"]))
                continue
            grupos[(inst, coluna)].append(
                (int(linha["melhor_valor"]), float(linha["tempo_s"]), linha["semente"]))
    colunas = [("guloso", None)] + [("randomizado", a) for a in sorted(alfas)] + [("reativo", None)]
    return grupos, colunas, inviaveis


def ler_referencia(caminho):
    """Lê 'instancia;max' (aceita vírgula ou ponto e vírgula; linhas com # são ignoradas)."""
    ref = {}
    if not os.path.exists(caminho):
        return ref
    with open(caminho, encoding="utf-8") as f:
        for linha in f:
            linha = linha.strip()
            if not linha or linha.startswith("#"):
                continue
            partes = [p.strip() for p in linha.replace(",", ";").split(";")]
            if len(partes) < 2 or partes[0].lower() == "instancia" or partes[1] == "":
                continue
            ref[nome_instancia(partes[0])] = int(float(partes[1]))
    return ref


def titulo(coluna):
    alg, alfa = coluna
    if alg == "randomizado":
        return f"Rand. a={alfa:g}"
    return alg.capitalize()


def desvio(maximo, z):
    return (maximo - z) / maximo * 100.0


def fmt(x, casas):
    return "" if x is None else f"{x:.{casas}f}"


def latex_escape(texto):
    return texto.replace("_", r"\_")


def linha_latex(nome, valores, casas, melhor_e_maior, pular=0):
    """Uma linha de tabela LaTeX com o melhor valor da linha em negrito.
    pular = quantas colunas do começo (ex.: Literatura) não entram na escolha do negrito."""
    presentes = [v for v in valores[pular:] if v is not None]
    alvo = None
    if presentes:
        alvo = max(presentes) if melhor_e_maior else min(presentes)
    celulas = []
    for i, v in enumerate(valores):
        if v is None:
            celulas.append("--")
        elif i >= pular and alvo is not None and abs(v - alvo) < 1e-9:
            celulas.append(r"\textbf{" + fmt(v, casas) + "}")
        else:
            celulas.append(fmt(v, casas))
    return latex_escape(nome) + " & " + " & ".join(celulas) + r" \\"


def escrever_csv(caminho, cabecalho, linhas):
    with open(caminho, "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(cabecalho)
        w.writerows(linhas)


def main():
    p = argparse.ArgumentParser(description="Gera as tabelas do relatório a partir do execucoes.csv")
    p.add_argument("--csv", default="resultados/execucoes.csv")
    p.add_argument("--referencia", default="instancias/literatura/referencia.csv")
    p.add_argument("--saida", default="resultados/tabelas")
    p.add_argument("--casas", type=int, default=2, help="casas decimais nas tabelas")
    p.add_argument("--gerar-modelo", action="store_true",
                   help="cria o arquivo de referência com as instâncias do CSV e a coluna Max vazia")
    args = p.parse_args()

    if not os.path.exists(args.csv):
        sys.exit(f"Arquivo não encontrado: {args.csv}")

    grupos, colunas, inviaveis = ler_execucoes(args.csv)
    instancias = sorted({inst for (inst, _) in grupos})

    if args.gerar_modelo:
        if os.path.exists(args.referencia):
            sys.exit(f"{args.referencia} já existe; apague ou use outro caminho com --referencia")
        os.makedirs(os.path.dirname(args.referencia) or ".", exist_ok=True)
        with open(args.referencia, "w", encoding="utf-8") as f:
            f.write("# instancia;max  (coluna Max das Tabelas S1 e S2 do material suplementar)\n")
            f.write("instancia;max\n")
            for inst in instancias:
                f.write(f"{inst};\n")
        print(f"Modelo criado em {args.referencia} com {len(instancias)} instâncias. Preencha a coluna max.")
        return

    ref = ler_referencia(args.referencia)
    os.makedirs(args.saida, exist_ok=True)
    c = args.casas

    # ---------- avisos ----------
    if inviaveis:
        print(f"AVISO: {len(inviaveis)} execuções reprovadas pelo verificador foram descartadas:")
        for inst, alg, s in inviaveis[:10]:
            print(f"  {inst} {alg} semente {s}")
    for (inst, col), execs in sorted(grupos.items()):
        if len(execs) != SEMENTES_ESPERADAS:
            print(f"AVISO: {inst} {titulo(col)} tem {len(execs)} execuções (esperado {SEMENTES_ESPERADAS})")
    sem_ref = [i for i in instancias if i not in ref]
    if sem_ref:
        print(f"AVISO: {len(sem_ref)} instâncias sem valor de referência (sem desvio): {', '.join(sem_ref[:8])}"
              + (" ..." if len(sem_ref) > 8 else ""))

    # ---------- cálculo ----------
    melhor, media, tempo = {}, {}, {}
    for inst in instancias:
        for col in colunas:
            execs = grupos.get((inst, col))
            if not execs:
                melhor[inst, col] = media[inst, col] = tempo[inst, col] = None
                continue
            valores = [v for v, _, _ in execs]
            melhor[inst, col] = max(valores)
            media[inst, col] = mean(valores)
            tempo[inst, col] = mean(t for _, t, _ in execs)

    def dev(tabela, inst, col):
        if inst not in ref or tabela[inst, col] is None:
            return None
        return desvio(ref[inst], tabela[inst, col])

    negativos = [(inst, titulo(col), melhor[inst, col]) for inst in instancias for col in colunas
                 if dev(melhor, inst, col) is not None and dev(melhor, inst, col) < -1e-9]
    if negativos:
        print("ATENÇÃO: soluções melhores que a literatura (confira com o verificador antes de relatar):")
        for inst, alg, v in negativos:
            print(f"  {inst} {alg}: {v} folhas, Max = {ref[inst]}")

    titulos = [titulo(col) for col in colunas]

    # ---------- CSVs ----------
    cab_val = ["instancia", "literatura"]
    for t in titulos:
        cab_val += [f"{t} melhor", f"{t} media"]
    linhas_val = []
    for inst in instancias:
        linha = [inst, ref.get(inst, "")]
        for col in colunas:
            linha += [melhor[inst, col], fmt(media[inst, col], c)]
        linhas_val.append(linha)
    escrever_csv(os.path.join(args.saida, "valores.csv"), cab_val, linhas_val)

    medias_dev = {}
    for nome_arq, tabela in (("desvio_melhor", melhor), ("desvio_media", media)):
        linhas = []
        for inst in instancias:
            linhas.append([inst] + [fmt(dev(tabela, inst, col), c) for col in colunas])
        por_coluna = []
        for col in colunas:
            ds = [dev(tabela, inst, col) for inst in instancias if dev(tabela, inst, col) is not None]
            por_coluna.append(mean(ds) if ds else None)
        medias_dev[nome_arq] = por_coluna
        linhas.append(["Media"] + [fmt(x, c) for x in por_coluna])
        escrever_csv(os.path.join(args.saida, nome_arq + ".csv"), ["instancia"] + titulos, linhas)

    linhas_t = [[inst] + [fmt(tempo[inst, col], 4) for col in colunas] for inst in instancias]
    escrever_csv(os.path.join(args.saida, "tempo_medio.csv"), ["instancia"] + titulos, linhas_t)

    # ---------- LaTeX (só as linhas, para colar no modelo do relatório) ----------
    tex = []
    tex.append("% Colunas: " + " | ".join(titulos))
    tex.append("% Tabela 1a: melhor solução das 10 execuções (Literatura primeiro)")
    for inst in instancias:
        tex.append(linha_latex(inst, [ref.get(inst)] + [melhor[inst, col] for col in colunas], 0, True, pular=1))
    tex.append("")
    tex.append("% Tabela 1b: média das melhores soluções das 10 execuções (Literatura primeiro)")
    for inst in instancias:
        tex.append(linha_latex(inst, [ref.get(inst)] + [media[inst, col] for col in colunas], c, True, pular=1))
    for nome_arq, tabela, rotulo in (("desvio_melhor", melhor, "Tabela 2: desvio (%) da melhor solução"),
                                     ("desvio_media", media, "Tabela 3: desvio (%) da média")):
        tex.append("")
        tex.append(f"% {rotulo}")
        for inst in instancias:
            tex.append(linha_latex(inst, [dev(tabela, inst, col) for col in colunas], c, False))
        tex.append(r"\hline")
        tex.append(linha_latex("Média", medias_dev[nome_arq], c, False))
    tex.append("")
    tex.append("% Tempo médio (s) das 10 execuções")
    for inst in instancias:
        tex.append(linha_latex(inst, [tempo[inst, col] for col in colunas], 4, False))
    with open(os.path.join(args.saida, "tabelas.tex"), "w", encoding="utf-8") as f:
        f.write("\n".join(tex) + "\n")

    # ---------- resumo na tela ----------
    print(f"\n{len(instancias)} instâncias, {len(colunas)} colunas de algoritmo.")
    print("Desvio médio (%) em relação à literatura:")
    print("  " + " | ".join(f"{t}: melhor {fmt(m, c)} / média {fmt(a, c)}"
                            for t, m, a in zip(titulos, medias_dev["desvio_melhor"], medias_dev["desvio_media"])))
    print(f"Tabelas salvas em {args.saida}/")


if __name__ == "__main__":
    main()