# TRex3D

Projeto desenvolvido em C++ como trabalho de Computação Gráfica. Consiste em uma aplicação tridimensional inspirada no jogo Chrome Dino, com renderização realizada por software.

## Jogo
### Controles

| Tecla | Ação |
|---|---|
| Espaço | Saltar durante a partida |
| Espaço | Reiniciar após Game Over |
| Fechar janela | Encerrar a aplicação |

## Funcionalidades

- Cena tridimensional com personagem, obstáculos, terreno e sol.
- Movimentação do personagem por meio de saltos.
- Obstáculos esféricos com movimentação e rotação.
- Detecção de colisões.
- Iluminação ambiente, difusa e especular.
- Renderização de triângulos com rasterização por coordenadas baricêntricas.
- Z-buffer para cálculo de visibilidade.
- Pontuação baseada no tempo de sobrevivência.
- Reinício da partida após uma colisão.

## Tecnologias utilizadas

- **C++17**
- **CMake**
- **SFML 3.1.0**
- **Visual Studio 2022**
- **GoogleTest**

A SFML é utilizada para gerenciamento da janela, entrada do usuário, exibição da imagem renderizada e apresentação de elementos textuais. O processamento gráfico tridimensional é implementado por software.

## Estrutura do projeto

```text
TRex3D/
├── assets/
│   └── Blockblueprint.ttf
├── executavel/
│   ├── . . .
│   └── TRex3D.exe      # Arquivo do jogo para execução direta
├── external/
│   └── SFML/
├── include/
│   ├── game/
│   ├── graphics/
│   └── math/
├── src/
│   ├── game/
│   ├── graphics/
│   ├── math/
│   └── main.cpp
├── tests/
├── CMakeLists.txt
└── README.md
```

## Requisitos

Para compilar o projeto, são necessários:

- Windows 10 ou superior.
- CMake.
- SFML 3.1.0, disponibilizada no diretório `external/SFML`.

## Compilação

Abra um terminal na pasta raiz do projeto.

### 1. Configurar o CMake

```powershell
cmake -S . -B build
```

### 2. Compilar em modo Release

```powershell
cmake --build build --config Release
```

O executável será gerado em:

```text
build/Release/TRex3D.exe
```

### 3. Compilar em modo Debug

Caso queira compilar uma versão para desenvolvimento:

```powershell
cmake --build build --config Debug
```

O executável será gerado em:

```text
build/Debug/TRex3D.exe
```

## Execução

Após a compilação, execute o programa a partir da raiz do projeto:

```powershell
.\build\Release\TRex3D.exe
```

Certifique-se de que as DLLs da SFML e os recursos externos necessários estejam disponíveis junto ao executável ou nos caminhos esperados pela aplicação.

## Técnicas de Computação Gráfica

Entre as principais técnicas implementadas estão:

- Modelagem de objetos por malhas poligonais.
- Transformações geométricas utilizando matrizes 4×4.
- Transformação de câmera, projeção ortográfica e conversão para coordenadas de tela por meio do viewport, utilizando o pipeline proposto por Alvy Rey Smith.
- Rasterização de triângulos com coordenadas baricêntricas.
- Teste de profundidade utilizando Z-buffer.
- Modelo de iluminação constante com componentes ambiente, difusa e especular.
- Animação baseada em tempo decorrido (*delta time*).

## Autoria

Projeto acadêmico desenvolvido por Guilherme Marchiotti Ferraz para a disciplina de Computação Gráfica.