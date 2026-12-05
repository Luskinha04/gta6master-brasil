# GTAVI Master Brasil

Interface comunitária em português brasileiro, baseada no projeto MIT
[oakboat/gta6master](https://github.com/oakboat/gta6master), revisão e85c83a.
Não é uma versão oficial do projeto original nem do Darner.

## O que mudou

- Paleta escura com rosa e azul-ciano, degradê na seleção e nos switches ativos.
- Barra lateral com ícones vetoriais próprios, que pode ser recolhida.
- Q e E alternam as categorias quando a janela está em foco, exceto durante
  edição de texto, interação com controles ou menus suspensos.
- Dez categorias preservadas, com abas personalizadas Lua na seção Scripts.
- Português (Brasil) no menu principal e no carregador, com inglês e chinês mantidos.
- A interface continua em ImGui/Direct3D 11. Nenhuma dependência visual nova.
- A lógica do trainer, compatibilidade, scripts e nomes dos executáveis permanecem
  os mesmos. Nomes internos de modelos, mensagens de log técnico e textos de
  scripts de terceiros não foram traduzidos.

## Compilar para Windows x64

Este pacote contém código-fonte, não executáveis prontos.

Instale Visual Studio 2022 ou Build Tools 2022 com a carga de trabalho
"Desenvolvimento para desktop com C++", Windows SDK e CMake 3.24 ou superior.
Abra o terminal x64 Native Tools Command Prompt for VS 2022 na pasta extraída
(a que contém CMakeLists.txt).

Execute, uma linha por vez:

```bat
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DBUILD_TESTING=OFF
cmake --build build --config Release --parallel
cmake --install build --config Release --prefix build/install
```

A configuração baixa as dependências originais (ImGui, MinHook e Lua).
A compilação gera gta6master.exe, gta6master-cli.exe e gta6master.dll.
Os arquivos instalados ficam em build/install.

## Alternativa: GitHub Actions

1. Crie um repositório seu no GitHub e envie para ele os arquivos extraídos,
   incluindo a pasta oculta .github e o arquivo LICENSE original.
2. Abra Actions, selecione o fluxo Windows build e execute Run workflow
   (ou envie um commit para o branch main).
3. Após a execução bem-sucedida, baixe o artefato GTAVI-Master-windows-x64.
4. Extraia o ZIP interno GTAVI-Master-x64.zip.

## Idioma e uso

Faça backup da versão que já funciona. Mantenha o EXE e a DLL da mesma compilação
na mesma pasta. No carregador, selecione Language > Português (Brasil).
Se seu Windows estiver em português e a preferência for a do sistema, o idioma
será detectado automaticamente.

O menu mantém os atalhos Insert/F5 originais (configuráveis em Ajustes).
Q volta uma categoria, E avança. Esc fecha o painel. Clique no botão
com setas no topo da barra lateral para alternar entre ícones com texto e
somente ícones.

A compatibilidade de jogo/runtime é aquela do projeto original. A interface
não é um patch de desempenho do jogo e não garante compatibilidade com outros
runtimes. Consulte o README original para os requisitos.

## Testes desta edição

O cabeçalho visual foi compilado contra o ImGui v1.92.6 definido no CMake
e exercitado em um contexto sem janela gráfica. Foram testados os dez ícones,
desenho em degradê, reação do switch ao clique e geração de dados de renderização.
Também foram verificadas as entradas de tradução e os parâmetros de formatação.

O teste isolado pode ser repetido em uma máquina com g++ e o código do ImGui
v1.92.6 (substitua o caminho /caminho/imgui):

```sh
g++ -std=c++20 -I src -I /caminho/imgui tests/theme_smoke.cpp /caminho/imgui/imgui.cpp /caminho/imgui/imgui_draw.cpp /caminho/imgui/imgui_widgets.cpp /caminho/imgui/imgui_tables.cpp -o theme_smoke
./theme_smoke
```

A compilação integral para Windows, os testes do carregador e o teste com o
jogo não foram executados nesta edição. A primeira build Windows deve ser
validada antes de substituir a instalação funcional.

Licença MIT original preservada em LICENSE.
