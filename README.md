### Passos para Compilação

1.  **Clone o repositório**

    Use o seguinte comando para clonar o repositório junto com o submódulo do raylib:

    ```bash
    git clone --recurse-submodules --shallow-submodules --depth=1 https://github.com/ivysonnn/dim0126-ia-jogos-projeto
    cd dim0126-ia-jogos-projeto
    ```

    Caso já tenha clonado o repositório sem a flag `--recurse-submodules`, navegue até o diretório do projeto e execute:

    ```bash
    git submodule init
    git submodule update
    ```

2.  **Crie e acesse o diretório de build**

    ```bash
    mkdir build
    cd build
    ```

3.  **Gere os arquivos de projeto com o CMake**

    ```bash
    cmake ..
    ```

4.  **Compile o código fonte**

    ```bash
    cmake --build .
    ```

5.  **Execute o jogo**

    Após a compilação, o executável estará dentro do diretório `build`. Para executá-lo:

    ```bash
    ./dim0126-ia-jogos-projeto
    ```
