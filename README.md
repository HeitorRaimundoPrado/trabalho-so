# Tabalho da disciplina Sistemas Operacionais - GBC 045

## Integrantes 

- Heitor Raimundo Domingues Pereira do Prado
- Victor Augusto Arantes Borges

## Estrutura do repositório

* `code/` — Biblioteca multiplataforma (`platform_thread.h` e `platform_thread.c`)
* `testes/` — Código de teste/benchmark (`teste.c` e demais arquivos `.c`/`.h` associados)
* `dados/` — Arquivos CSV brutos das execuções
* `experimentos/` — Scripts de análise e geração de gráficos
* `video/` — Vídeo da apresentação/demonstração

## Como compilar e rodar

### Linux (GCC / POSIX)

Na raiz do repositório:

```bash
gcc -std=c11 -O2 -Wall -Wextra -Icode -Itestes code/platform_thread.c testes/*.c -o testes/benchmark -pthread
./testes/benchmark

```

### Windows (MinGW-w64 / Win32 nativo)

No Prompt de Comando ou PowerShell, na raiz do repositório:

```bat
gcc -std=c11 -O2 -Wall -Wextra -Icode -Itestes code\platform_thread.c testes\*.c -o testes\benchmark.exe
testes\benchmark.exe

```

### Análise dos resultados (Python)

Com os CSVs em `dados/` (ou ajustando o caminho no script):

```bash
python3 -m pip install matplotlib pandas
python3 experimentos/gerar_metricas.py
python3 experimentos/gerar_graficos.py
```
