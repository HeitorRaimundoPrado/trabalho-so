import pandas as pd

LOCK_MAP = {0: "Mutex", 1: "Spinlock"}
DUR_MAP = {
    0: "Curta (~0 µs)",
    1: "Média (~1 µs)",
    2: "Longa (~100 µs)",
}
THREADS_ORDER = [1, 2, 4, 8, 16]


def calcular_e_imprimir(csv_path: str, nome_so: str) -> pd.DataFrame:
    df = pd.read_csv(csv_path)

    agg = (
        df.groupby(["Tipo_Duracao", "Tipo_Lock", "Threads"], as_index=False)
        .agg(
            vazao_media=("Vazao_Acessos_s", "mean"),
            vazao_dp=("Vazao_Acessos_s", "std"),
            tempo_medio=("Tempo_Total_s", "mean"),
            tempo_dp=("Tempo_Total_s", "std"),
            n_reps=("Repeticao", "count"),
        )
    )

    agg["Lock"] = agg["Tipo_Lock"].map(LOCK_MAP)
    agg["Duracao"] = agg["Tipo_Duracao"].map(DUR_MAP)

    agg["Threads"] = pd.Categorical(agg["Threads"], categories=THREADS_ORDER, ordered=True)
    agg = agg.sort_values(["Tipo_Duracao", "Tipo_Lock", "Threads"]).reset_index(drop=True)

    print(f"\n{'=' * 88}")
    print(f"RESULTADOS: {nome_so} ({csv_path})")
    print(f"{'=' * 88}")
    print(
        f"{'Duração':<16} | {'Lock':<8} | {'N':>2} | "
        f"{'Vazão Média ± DP (aq/s)':<26} | {'Tempo Médio ± DP (s)':<24} | {'n':>2}"
    )
    print("-" * 88)

    for _, row in agg.iterrows():
        vazao_str = f"{row['vazao_media']:.2e} ± {row['vazao_dp']:.2e}"
        tempo_str = f"{row['tempo_medio']:.6f} ± {row['tempo_dp']:.6f}"
        print(
            f"{row['Duracao']:<16} | {row['Lock']:<8} | {int(row['Threads']):>2} | "
            f"{vazao_str:<26} | {tempo_str:<24} | {int(row['n_reps']):>2}"
        )

    return agg


if __name__ == "__main__":
    calcular_e_imprimir("dados/resultados_benchmark_linux.csv", "Linux")
    calcular_e_imprimir("dados/resultados_benchmark.csv", "Windows")
