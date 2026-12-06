# Sorting Algorithms Benchmark

**Análise Comparativa Experimental: O Impacto do Custo das Instruções Práticas em Algoritmos O(n²)**

![C](https://img.shields.io/badge/C-00599C?logo=c&logoColor=white) ![Windows](https://img.shields.io/badge/Windows-POSIX%20not%20required-0078D4) ![GCC](https://img.shields.io/badge/GCC--O0-334155)

Pesquisa acadêmica individual de **José Matheus Cristo**, desenvolvida na disciplina de Estrutura de Dados 2 — Engenharia de Computação, UTFPR Apucarana.

*An individual experimental study of Bubble Sort and Insertion Sort in C, exploring how operation counts and implementation details relate to observed execution time.*

[Artigo completo / Full paper](docs/artigo.pdf) · [Apresentação / Slides](docs/apresentacao.pdf) · [Dados originais / Original data](data/dados_coletados.xlsx) · [Código / Source](src/comparacao.c)

## Objetivo | Research question

Investigar diferenças de desempenho entre algoritmos da mesma classe assintótica no caso médio e pior caso: O(n²). O estudo compara o Bubble Sort com interrupção antecipada e o Insertion Sort, utilizando vetores de inteiros aleatórios, ordenados e inversos.

## Resultados | Results

![Gráficos dos tempos experimentais para vetores aleatórios e inversos](assets/benchmark.svg)

Tempos reportados no artigo, para 50.000 elementos:

| Cenário / Input | Bubble Sort (ms) | Insertion Sort (ms) | Razão B/I |
| --- | ---: | ---: | ---: |
| Aleatório / Random | 6658.03 | 2068.43 | 3.22× |
| Ordenado / Sorted | 0.12 | 0.16 | 0.75× |
| Inverso / Reverse | 6362.94 | 4122.38 | 1.54× |

Nos vetores inversos de 50.000 elementos, ambos contabilizaram 1.249.975.000 comparações e operações de troca (Bubble) ou deslocamento (Insertion). A diferença de tempo ilustra como a contagem de operações e os detalhes de implementação podem importar mesmo dentro da mesma classe Big-O.

*The insertion implementation was faster in the recorded random and reverse-sorted cases. These results are specific to the recorded environment and are not a universal ranking.*

## Metodologia | Methodology

| Parâmetro | Configuração |
| --- | --- |
| Linguagem / Language | C |
| Compilador / Compiler | GCC (MinGW), -O0 |
| Sistema / OS | Windows |
| CPU | AMD Ryzen 5 3600 |
| RAM | ~16 GB |
| Tamanhos / Sizes | 10k, 20k, 30k, 40k, 50k |
| Cenários / Inputs | Random, sorted, reverse |
| Tempo / Timing | QueryPerformanceCounter / QueryPerformanceFrequency |
| Memória / Memory | GetProcessMemoryInfo — PeakWorkingSetSize |
| Contadores / Counters | Comparações, swaps ou deslocamentos |

## Reprodução | Reproduction

Requisitos: Windows, GCC/MinGW e PSAPI. Em um terminal com GCC disponível:

```powershell
git clone https://github.com/Matheus0402/sorting-algorithms-benchmark.git
cd sorting-algorithms-benchmark
gcc -O0 -o comparacao.exe src/comparacao.c -lpsapi
.\comparacao.exe
```

O programa executa os 30 testes (2 algoritmos × 3 cenários × 5 tamanhos), imprime informações do sistema e os resultados no terminal. A compilação nativa no Linux exige adaptação das APIs específicas do Windows, que não foi feita para preservar o original.

## Estrutura | Repository layout

| Caminho | Conteúdo |
| --- | --- |
| [src/comparacao.c](src/comparacao.c) | Código-fonte original, preservado |
| [docs/artigo.pdf](docs/artigo.pdf) | Artigo acadêmico original |
| [docs/apresentacao.pdf](docs/apresentacao.pdf) | Slides originais |
| [data/dados_coletados.xlsx](data/dados_coletados.xlsx) | Planilha experimental original |
| [data/resultados_artigo.csv](data/resultados_artigo.csv) | Transcrição da Tabela 3, com tempos arredondados como no artigo |
| [assets/tabela_original.png](assets/tabela_original.png) | Imagem original dos dados |
| [assets/benchmark.svg](assets/benchmark.svg) | Gráfico elaborado a partir da Tabela 3 |

## Limitações e próximos passos | Limitations and future work

- O programa usa srand(time(NULL)) e gera separadamente os vetores aleatórios para cada algoritmo; uma comparação pareada com cópias do mesmo vetor e semente fixa melhoraria a reprodutibilidade.
- O pico de working set é acumulado ao longo da vida do processo, não uma medição isolada do consumo de cada algoritmo.
- Os contadores registram swaps/deslocamentos no código, não transações físicas de RAM, instruções de máquina ou cache misses. Explicações microarquiteturais exigiriam instrumentação adicional.
- O programa original executa uma medição por combinação. Repetições, mediana e dispersão, verificação de ordenação e comparação entre níveis de otimização seriam extensões úteis.
- A compilação e os resultados históricos são os do ambiente descrito no artigo; não foi realizada nova execução do benchmark para esta publicação.

## Autor | Author

**José Matheus Cristo** — Engenharia de Computação, UTFPR Apucarana.

[LinkedIn](https://www.linkedin.com/in/josematheuscristo/) · [GitHub](https://github.com/Matheus0402)

Trabalho acadêmico. Consulte o artigo para a discussão completa e as referências bibliográficas. Nenhuma licença adicional foi atribuída ao material original.
