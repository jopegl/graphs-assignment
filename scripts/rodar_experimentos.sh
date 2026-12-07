#!/usr/bin/env bash
# Responsável: P4
# Roda os experimentos do trabalho. Para cada instância e cada uma das 10 sementes:
#   - guloso
#   - guloso randomizado, uma vez para cada α
#   - guloso randomizado reativo, com todos os α juntos
#
# Uso (a partir da raiz do repositório):
#   scripts/rodar_experimentos.sh                      # conjunto padrão (ver INSTANCIAS abaixo)
#   scripts/rodar_experimentos.sh arq1.txt arq2.txt    # só as instâncias passadas

set -uo pipefail

# ---------- configuração ----------
BIN=./bin/arvore
CASOS=instancias/literatura/casos
SAIDA=resultados

ALFAS=(0.1 0.2 0.5)               # trocar pelos 3 α escolhidos pelo grupo
SEMENTES=(1 2 3 4 5 6 7 8 9 10)     # 10 sementes diferentes e fixas: dá pra repetir tudo
IT_RANDOMIZADO=30                   # mínimo da especificação
IT_REATIVO=300                      # mínimo da especificação
BLOCO=30                            # entre 30 e 50

# Conjunto padrão: as 41 instâncias "Existing", o caso real de Arasbaran e as
# grandes de densidade 5%, 10% e 20% (as de 50% e 70% levam mais de 1 min por execução).
INSTANCIAS_PADRAO=(
    "$CASOS"/Existing_Instances/*.txt
    "$CASOS"/Arasbaran_Real_Case/*.txt
    "$CASOS"/New_Large_Scale_Instances/V*_d05.txt
    "$CASOS"/New_Large_Scale_Instances/V*_d10.txt
    "$CASOS"/New_Large_Scale_Instances/V*_d20.txt
)
# ----------------------------------

make || { echo "Falha ao compilar"; exit 1; }

if [ "$#" -gt 0 ]; then
    INSTANCIAS=("$@")
else
    INSTANCIAS=("${INSTANCIAS_PADRAO[@]}")
fi

# Guarda o CSV anterior com data/hora, para não misturar com execuções de teste
mkdir -p "$SAIDA"
if [ -f "$SAIDA/execucoes.csv" ]; then
    mv "$SAIDA/execucoes.csv" "$SAIDA/execucoes_$(date +%Y%m%d_%H%M%S).csv"
fi

ALFAS_LISTA=$(IFS=,; echo "${ALFAS[*]}")   # "0.1,0.2,0.3" para o -alfas
total=${#INSTANCIAS[@]}
falhas=0
n=0

rodar() {
    if ! "$BIN" "$@" -o "$SAIDA" > /dev/null; then
        echo "  !! falhou: $*"
        falhas=$((falhas + 1))
    fi
}

inicio=$(date +%s)
for inst in "${INSTANCIAS[@]}"; do
    n=$((n + 1))
    if [ ! -f "$inst" ]; then
        echo "Instância não encontrada: $inst"
        continue
    fi
    echo "[$n/$total] $inst"
    for s in "${SEMENTES[@]}"; do
        rodar -i "$inst" -a guloso -s "$s"
        for a in "${ALFAS[@]}"; do
            rodar -i "$inst" -a randomizado -alfa "$a" -it "$IT_RANDOMIZADO" -s "$s"
        done
        rodar -i "$inst" -a reativo -alfas "$ALFAS_LISTA" -it "$IT_REATIVO" -b "$BLOCO" -s "$s"
    done
done

echo
echo "Fim em $(( $(date +%s) - inicio )) s. Execuções com falha: $falhas"
echo "Resultados em $SAIDA/execucoes.csv"