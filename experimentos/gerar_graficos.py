import matplotlib.pyplot as plt
import pandas as pd

LOCK_MAP = {0: "Mutex", 1: "Spinlock"}
DUR_MAP = {
    0: "Curta (~0 µs)",
    1: "Média (~1 µs)",
    2: "Longa (~100 µs)",
}
THREADS_ORDER = [1, 2, 4, 8, 16]


def processar_e_plotar(csv_path: str, nome_so: str, saida_png: str) -> None:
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

    print(f"\n=== {nome_so} ({csv_path}) ===")
    for _, row in agg.iterrows():
        print(
            f"Lock={LOCK_MAP[row['Tipo_Lock']]:8s} | "
            f"Dur={DUR_MAP[row['Tipo_Duracao']]:15s} | "
            f"N={int(row['Threads']):2d} | "
            f"Vazão={row['vazao_media']:.2e} ± {row['vazao_dp']:.2e} aq/s | "
            f"Tempo={row['tempo_medio']:.6f} ± {row['tempo_dp']:.6f} s (n={int(row['n_reps'])})"
        )

    fig, axes = plt.subplots(1, 2, figsize=(13, 5))
    fig.suptitle(
        f"Tema 1 — Mutex vs. Spinlock ({nome_so}, média ± DP, n=30)",
        fontsize=13,
        fontweight="bold",
    )

    cores = {0: "#1f77b4", 1: "#d62728", 2: "#2ca02c"}
    marcadores = {0: "o", 1: "s", 2: "^"}

    # Gráfico 1: Vazão vs. Número de Threads
    ax1 = axes[0]
    for d_cod, d_label in DUR_MAP.items():
        for l_cod, l_label in LOCK_MAP.items():
            sub = (
                agg[(agg["Tipo_Duracao"] == d_cod) & (agg["Tipo_Lock"] == l_cod)]
                .set_index("Threads")
                .reindex(THREADS_ORDER)
                .reset_index()
            )
            estilo = "-" if l_cod == 1 else "--"
            ax1.errorbar(
                sub["Threads"],
                sub["vazao_media"],
                yerr=sub["vazao_dp"],
                label=f"{l_label} - {d_label}",
                color=cores[d_cod],
                marker=marcadores[d_cod],
                linestyle=estilo,
                capsize=3,
            )

    ax1.set_xscale("log", base=2)
    ax1.set_xticks(THREADS_ORDER)
    ax1.get_xaxis().set_major_formatter(plt.ScalarFormatter())
    ax1.set_yscale("log")
    ax1.set_xlabel("Número de Threads (N)")
    ax1.set_ylabel("Vazão (aquisições/s, escala log)")
    ax1.set_title("(1) Vazão vs. Número de Threads")
    ax1.grid(True, which="both", linestyle=":", alpha=0.5)
    ax1.legend(fontsize=7.5, ncol=2)

    # Gráfico 2: Diferença de vazão (Spinlock - Mutex) para evidenciar cruzamento em y = 0
    ax2 = axes[1]
    for d_cod, d_label in DUR_MAP.items():
        sub_m = (
            agg[(agg["Tipo_Duracao"] == d_cod) & (agg["Tipo_Lock"] == 0)]
            .set_index("Threads")
            .reindex(THREADS_ORDER)
        )
        sub_s = (
            agg[(agg["Tipo_Duracao"] == d_cod) & (agg["Tipo_Lock"] == 1)]
            .set_index("Threads")
            .reindex(THREADS_ORDER)
        )
        diff = sub_s["vazao_media"] - sub_m["vazao_media"]
        ax2.plot(
            THREADS_ORDER,
            diff.values,
            label=f"Spinlock - Mutex ({d_label})",
            color=cores[d_cod],
            marker=marcadores[d_cod],
            linewidth=2,
        )

    ax2.axhline(0, color="black", linestyle="--", linewidth=1.2, label="Inversão (0)")
    ax2.set_xscale("log", base=2)
    ax2.set_xticks(THREADS_ORDER)
    ax2.get_xaxis().set_major_formatter(plt.ScalarFormatter())
    ax2.set_xlabel("Número de Threads (N)")
    ax2.set_ylabel("Diferença de Vazão: Spinlock − Mutex (aq/s)")
    ax2.set_title("(2) Ponto de Inversão (Spinlock vs. Mutex)")
    ax2.grid(True, linestyle=":", alpha=0.5)
    ax2.legend(fontsize=8)

    plt.tight_layout(rect=[0, 0, 1, 0.94])
    plt.savefig(saida_png, dpi=300)
    plt.close()


if __name__ == "__main__":
    processar_e_plotar("dados/resultados_benchmark_linux.csv", "Linux", "grafico_linux.png")
    processar_e_plotar("dados/resultados_benchmark.csv", "Windows", "grafico_windows.png")
