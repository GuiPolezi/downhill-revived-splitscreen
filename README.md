# Downhill Revived: edição com tela dividida

**Português (Brasil)** · [English](README.en.md)

Jogue *Downhill Domination* (PlayStation 2, 2003) no PC, com tela dividida para até 4 jogadores.

### [⬇ Baixar para Windows (versão de teste)](https://github.com/GuiPolezi/downhill-revived-splitscreen/releases/download/teste-0.8.13-1/DownhillRevived-0.8.13-telas-teste-win.zip)

O arquivo tem 21 MB e já vem compilado. Todas as versões ficam na [página de Releases](https://github.com/GuiPolezi/downhill-revived-splitscreen/releases).

> **A ISO do jogo não está incluída.** Você precisa da sua própria cópia do disco **americano** (`SCUS-97177`). Outras regiões e imagens modificadas não funcionam.

## Do que você precisa

| | Mínimo (cerca de 60 fps em 1x ou 2x) | Recomendado (4x ou mais) |
|---|---|---|
| **Sistema** | Windows 10 ou 11, 64 bits | Windows 10 ou 11, 64 bits |
| **Processador** | 4 threads, de 2016 ou mais novo | 6 núcleos |
| **Placa de vídeo** | Com Direct3D 12 ou Vulkan; integrada serve | GTX 1060, RX 580 ou melhor |
| **Memória** | 4 GB | 8 GB |
| **Espaço em disco** | Cerca de 3 GB, contando a ISO | Cerca de 3 GB, contando a ISO |

Esses requisitos são do projeto original. A tela dividida pode exigir mais do PC.

## Como instalar e jogar

1. **[Baixe o `.zip`](https://github.com/GuiPolezi/downhill-revived-splitscreen/releases/download/teste-0.8.13-1/DownhillRevived-0.8.13-telas-teste-win.zip).**
2. **Extraia tudo:** clique com o botão direito no arquivo, escolha **Extrair Tudo** e selecione uma pasta. Não abra o jogo de dentro do `.zip`.
3. **Coloque a sua ISO** na pasta extraída, ao lado do `Jogar.bat`, com o nome `jogo.iso`.
4. **Abra o `Jogar.bat`** com dois cliques.

A pasta deve ficar assim:

```text
DownhillRevived-0.8.13-telas-teste
├── Jogar.bat          abra este
├── jogo.iso           a sua ISO
├── dhd64.exe
├── dxcompiler.dll
├── dhd.ini
└── LEIA-ME.txt e licenças
```

**Se o Windows mostrar um aviso:** o programa não tem assinatura digital. Se você baixou desta página, clique em **Mais informações** e depois em **Executar assim mesmo**.

## Controles

Controles de Xbox, PlayStation, Switch Pro, 8BitDo e muitos outros são reconhecidos automaticamente. Na tela dividida, use um controle para cada jogador.

Também dá para jogar no teclado:

| Tecla | O que faz |
|---|---|
| Setas | Navegar nos menus; virar e inclinar |
| Espaço ou X | Confirmar; pedalar (duas vezes: arrancada) |
| Enter | START: iniciar a corrida e pausar |
| Esc | Voltar; pausar durante a corrida |
| S ou Backspace | Frear |
| W | Arrancada |
| F | Derrapar |
| Z / C | Soco / chute |
| A / D / Q / E | Manobras; E também é o pulo |
| Tab + cima ou baixo | Trocar a câmera |

Para mudar os botões, abra **OPTIONS → REVIVED SETTINGS → Controls** no jogo.

## O que há de novo na tela dividida

No PS2, o modo para 3 ou 4 jogadores tinha só 5 pistas e nenhum adversário controlado pelo computador. Esta edição traz:

- **As 24 pistas de corrida** liberadas para 3 ou 4 jogadores, sem mudar o seu progresso salvo.
- **Adversários controlados pelo computador:** escolha `RACE` para correr com eles ou `RACE (no AI)` para correr só entre amigos.
- **Minimapa** com a posição de cada jogador: P1 azul, P2 vermelho, P3 amarelo e P4 verde.
- **Diferença de tempo** nos checkpoints.
- **Céu ao fundo**, opcional.
- **Correções** na largada, nos resultados e em travamentos com 4 jogadores.

As opções da tela dividida ficam em **OPTIONS → REVIVED SETTINGS → Game**.

Carreira e Arcade em tela dividida para o jogo completo ainda estão nos planos e **não estão prontos**.

## Configurações e jogo salvo

Resolução, tela cheia, widescreen, limite de fps e outros ajustes ficam em **OPTIONS → REVIVED SETTINGS**. Tudo é guardado na pasta do jogo:

| Arquivo ou pasta | Para que serve |
|---|---|
| `dhd.ini` | Suas configurações |
| `saves` | Seu progresso; aparece depois que você salva pela primeira vez |
| `dhd.log` | Registro da última vez que o jogo abriu |

**Para atualizar:** extraia a versão nova em outra pasta e copie para ela `jogo.iso`, `dhd.ini` e `saves`.

**Para desinstalar:** apague a pasta do jogo. Se quiser manter o progresso, copie `saves` antes.

## Problemas comuns

| Problema | O que fazer |
|---|---|
| Aparece "Falta a ISO do jogo" | Confira se a ISO está ao lado do `Jogar.bat` com o nome `jogo.iso`. O Windows pode esconder o final do nome e deixar o arquivo como `jogo.iso.iso`: ative **Exibir → Extensões de nomes de arquivos** para ver. |
| O jogo não aceita a ISO | Use uma cópia sem modificações do disco americano, `SCUS-97177`. |
| O jogo não abre ou fecha sozinho | Extraia o `.zip` inteiro e atualize o driver da placa de vídeo. |
| Está lento | Diminua a resolução em **REVIVED SETTINGS → Graphics** e feche outros programas. |
| O controle não responde | Conecte o controle antes de abrir o jogo e feche programas que mudam os botões. |

Não resolveu? Envie o arquivo `dhd.log` para quem compartilhou o jogo com você e conte o que aconteceu. Se você já abriu o jogo de novo depois do problema, envie também o `dhd-previous.log`.

## Situação desta versão

Esta é uma **versão de teste**, verificada em um único PC com GTX 1060.

- **Funcionou:** abrir o jogo, os menus e a corrida de demonstração, a quase 60 fps.
- **Ainda não verificado nesta versão:** corrida completa, controles, tela dividida, som, salvamento e modo online.

## Compilar o código

Só é necessário para quem quer modificar o projeto. Siga o guia [docs/BUILDING.md](docs/BUILDING.md), em inglês. O [guia completo do jogador](docs/PLAYING.md) também está em inglês.

## Aviso legal

Este é um projeto de fãs, sem ligação com a Sony Interactive Entertainment, a Incognito Entertainment ou outros donos dos direitos do jogo. A ISO, as texturas, as músicas e os vídeos não são distribuídos aqui: o jogo lê tudo da sua própria cópia do disco. O jogo original, seus dados, nomes e marcas pertencem aos respectivos donos.

## Créditos e licença

- Projeto original: **[Downhill Revived](https://github.com/skuza-oss/downhill-revived)**, de **Skuza** e colaboradores. Se gostou, apoie no [Ko-fi](https://ko-fi.com/skuza).
- Edição com tela dividida: **[Hajimbo04](https://github.com/Hajimbo04/downhill-revived-splitscreen)**.
- Outros projetos usados: [docs/CREDITS.md](docs/CREDITS.md).
- Licença: **[GPL-3.0-or-later](LICENSE)**.
