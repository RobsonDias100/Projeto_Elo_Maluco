# 🔗 Elo Maluco

![C++](https://img.shields.io/badge/C++-blue) ![Algoritmo de Busca](https://img.shields.io/badge/Algoritmo-Busca%20Recursiva-green)

Solver automático para o puzzle **Elo Maluco** — um jogo de encaixe de peças coloridas em formato de elo. O programa encontra a sequência de movimentos para resolver o estado dado, usando busca recursiva com controle de estados visitados.

## Sobre o jogo

O Elo Maluco é representado por uma grade 4×4 de faces coloridas. Cada face possui uma **cor** (Vermelho, Verde, Amarelo, Branco) e uma **parte** (Superior, Intermediário, Inferior). O objetivo é organizar as colunas de forma que cada uma contenha peças da mesma cor nas partes corretas.

## Funcionalidades

- Carregamento de estado inicial via arquivo XML
- Geração de estado inicial aleatório
- Solver automático por busca recursiva (profundidade máxima: 50)
- Exibição do passo a passo da solução
- Exportação da solução para arquivo XML

## Movimentos disponíveis

| Código | Descrição |
|--------|-----------|
| `mfb`  | Mover face de baixo para cima |
| `mfc`  | Mover face de cima para baixo |
| `rse`  | Rotacionar fileira superior para esquerda |
| `rsd`  | Rotacionar fileira superior para direita |
| `rie`  | Rotacionar fileira inferior para esquerda |
| `rid`  | Rotacionar fileira inferior para direita |

## Como executar

### Pré-requisitos
- Compilador C++ (g++ ou equivalente)
- CodeBlocks (opcional)

### Compilação
```bash
g++ -o EloMaluco main.cpp
```

### Execução
```bash
./EloMaluco
```

## Formato do arquivo XML de entrada

```xml
<row>
  <col>vms</col>
  <col>ams</col>
  <col>vds</col>
  <col>brs</col>
</row>
```

### Legenda dos códigos

| Prefixo | Cor      | Sufixo | Parte         |
|---------|----------|--------|---------------|
| `vm`    | Vermelho | `s`    | Superior      |
| `am`    | Amarelo  | `m`    | Intermediário |
| `vd`    | Verde    | `i`    | Inferior      |
| `br`    | Branco   |        |               |
| `vzo`   | Vazio    |        |               |

## Projeto Relacionado

- 🖥️ [EloMaluco-Interface-Grafica](https://github.com/RobsonDias100/EloMaluco-Interface-Grafica) — Interface gráfica em OpenGL/C desenvolvida para o mesmo puzzle.

## Autores

- Robson Dias Carvalho Soares
- Thiago Couto

> Trabalho acadêmico — Projeto e Análise de Algoritmos (PAA) — UNIFEI Campus Itabira — 2024.2