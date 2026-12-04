<p align="center">
  <img src="../assets/banner-ps5-backup-center.svg" alt="PS5 Backup Center" width="100%">
</p>

[English](../../README.md) · [Français](README.fr.md) · [Français (Canada)](README.fr-CA.md) · [Español](README.es.md) · [Español (Latinoamérica)](README.es-419.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Deutsch](README.de.md) · [Italiano](README.it.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Türkçe](README.tr.md) · [Русский](README.ru.md) · [简体中文](README.zh-Hans.md) · [繁體中文](README.zh-Hant.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Tiếng Việt](README.vi.md) · [العربية](README.ar.md)

## 3.3.0

- Cópias: um cartão Cópia completa (último arquivo, Copiar, Repor, plano, arquivos por consola); o Lixo passa para ≡ Ações.
- Cópia completa: marcar os jogos inclui todos (interno, discos externos, instalados pela consola, pacotes .pkg), com o total real.
- Transferências › Cópia completa › Restaurar: escolha uma cópia completa (discos, NAS), veja o relatório — «se o seu SSD estiver intacto» e «se o seu SSD se perder» — e depois um plano que compara cada categoria com a consola sem mexer em nada.
- Restauro numa ordem segura (definições, progressos, apps, jogos, capturas): um ficheiro mais recente na consola é mantido, o que é substituído é guardado à parte antes, nunca durante um jogo. Contas e sistema: guiados mais tarde.
- Cópia completa › Restaurar: os progressos são repostos um a um pela importação verificada (jogo fechado, cópia de segurança, verificação final), no perfil escolhido; de outra PS5, cada perfil da cópia é associado a um perfil daqui (Options na TV, menus na web), com nova assinatura.
- Restaurar: «Verificar o arquivo» relê cada ficheiro de uma cópia completa (impressões do manifesto) e indica os que faltam ou estão danificados, antes de restaurar o que quer que seja.
- Cópia completa: as definições do Backup Center (planos, emuladores, preferências de sincronização, dispositivos sem as palavras-passe) estão no arquivo; ao restaurar, os planos em falta voltam e os dispositivos a religar são indicados.
- Cópia completa › relatório › Faça você: a lista de retoma, por ordem (nome da consola, arranque, IDs de conta, apps, dados guardados, ligações, Reprodução remota, aparelhos, cópia da Sony), cada passo verificado na consola.
- Planos: «Após cada partida» copia o progresso do jogo que acabou de fechar, 1 min depois, para o destino do plano.
- Cópia da Sony: copiada para o armazenamento interno, outra pen, um NAS, uma nuvem ou a outra PS5, e reposta numa pen USB para restaurar.
- Começar › Cópia da Sony na pen USB: guia até ao ecrã da Sony, nova cópia reconhecida no regresso, confirmação e depois cópia verificada para o NAS ou uma nuvem.
- Cópia completa › relatório › Troféus: reposição guiada, perfil de origem e de destino à escolha, cópia antes e anular; de outra PS5 só com a mesma conta.
- Transferências: modo simples por omissão (Copiar ou Mover); ≡ Ações › Modo avançado para Comprimir, Sincronizar, a cópia completa e os ficheiros.
- Transferências em curso passa a ser um gestor: Em curso, Em espera, Concluídas, Falhadas; pausa, retomar, «Passar para primeiro», pausar tudo.
- Transferências › Pacotes .pkg: os jogos instalados pela consola aparecem, podem ser copiados, movidos (uma confirmação) e desinstalados; também a partir da ficha do jogo (Triângulo › Enviar para… / Desinstalar).
- Transferências: de um NAS para outro, por Ficheiros (cópia verificada).
- Lixo: «Repor tudo» devolve de uma vez tudo o que lá foi parar no mesmo dia.
- Para um NAS, os ficheiros pequenos vão por três ligações em paralelo: uma cópia completa fica mais rápida.
- PS5 à distância: a PS5 abre sozinha a sua porta no router (UPnP, NAT-PMP) e diz o que bloqueia.
- Novos dispositivos: NAS por SFTP (palavra-passe ou chave; a chave do NAS é verificada em cada ligação) e por NFS (partilha encontrada sozinha), na TV e na web.
- Envie uma gravação ou um jogo a um amigo, sempre depois de «Aceitar» na TV dele: a gravação dele é guardada primeiro, e o acesso dado só serve para esse envio.
- Gravações PS4: são repostas na consola como as PS5 (imagem e chave da gravação), a partir de uma cópia ou de uma cópia completa, com a mesma cópia de segurança e a mesma verificação.
- Na primeira instalação, quatro ecrãs: Boas-vindas, O essencial, A app irmã, Telemóvel. Nunca depois de uma atualização.
- Definições: 11 secções com os nomes e a ordem do PS5 Center; cada definição mantém o seu lugar, □ (ou as pílulas na web) passa de uma parte à outra de uma secção.
- Notificações: cada uma pode ser marcada como vista ou apagada; as mais recentes no topo; «Marcar tudo como visto».
- PS5 Center, a aplicação irmã para gerir todas as suas consolas: partilha o motor do Backup Center, tem a sua própria página web (porta 52372) e instala-se a partir do Backup Center.

<p align="center">
  <img src="../assets/screenshots/en-oled-home.png" alt="PS5 Backup Center — Ecrã inicial" width="88%">
</p>

[Primeiros passos](../guides/01-start.pt-PT.md) · [Multimédia](../media.md)

# PS5 Backup Center

**Descarrega, instala e transfere os teus jogos.** Recebe jogos de uma PS5 emparelhada na rede local. Faz cópias de segurança, compara, sincroniza e restaura dados guardados entre PS5, discos USB, NAS e serviços na nuvem, na TV ou no navegador. Gere aplicações e DLC da PS5 e dados guardados da Switch e de emuladores compatíveis.

[Novidades 3.3.0](https://github.com/consolecenterstudio/ps5-backup-center/releases/tag/v3.3.0)

**A sua coleção. As suas partidas. As suas cópias de segurança.**

Identifique o que precisa de uma cópia de segurança, compare as cópias existentes e organize as trocas entre dispositivos. PS5 Backup Center reúne inventário, cópias, sincronização e transferências na televisão e no navegador.

**3.0.0 · GPL-3.0-or-later · 19 · 8**

**Siga-nos** · [X @CCenterStudio](https://x.com/CCenterStudio) · [YouTube @ConsoleCenterStudio](https://www.youtube.com/@ConsoleCenterStudio) · [Reddit @ConsoleCenterStudio](https://www.reddit.com/user/ConsoleCenterStudio/)

Software livre. Sem subscrição.

## O que pode fazer

- Explorar jogos, aplicações e ROMs; escolher conteúdo completo, partidas, estados ou definições compatíveis.
- Comparar cópias guardadas, gerir versões e agendar planos com rotação opcional.
- Acompanhar tarefas no navegador enquanto o motor continua após fechar a aplicação da televisão.

## Biblioteca · Sincro

As cópias guardadas e as partidas ativas são distintas. Escolha as cópias a manter entre PS5 ou com um NAS. Os identificadores locais podem variar entre consolas: a conta de destino importa. Switch ↔ Eden / ProsperoEden utiliza JKSV e ftpd na Switch. Aplicações e definições compatíveis têm regras próprias. Jogos completos usam Transferências.

## Novidades da 3.0

- Em dispositivos, adicione o NAS ou consola e confirme a identidade antes de guardar. No NAS, escolha o protocolo compatível, teste a ligação e selecione a pasta. Entre PS5, confirme o código de associação; na Switch prepare ftpd e uma exportação JKSV. FTP / FTPS, SMB e WebDAV são suportados. «Usado para» escolhe se o NAS serve para dados guardados, sincro ou ambos.
- Para a nuvem, abra Dispositivos › Nuvem: escolha um serviço S3 (Amazon S3, Backblaze B2, Wasabi, Cloudflare R2, Scaleway, OVHcloud, Synology C2…) e introduza as respetivas chaves — o código QR abre o mesmo formulário no seu telemóvel para as colar — ou pCloud, Koofr, Nextcloud com a sua conta. Liga o Google Drive e uma conta pessoal do OneDrive através do telemóvel. O acesso ao Dropbox é limitado durante o desenvolvimento.
- Teclado completo no ecrã.

## Novidades da 2.98

- **A biblioteca da outra PS5**: percorra daqui os jogos, apps e gravações dela (TV e web) e faça cópias de segurança à distância.
- **Ficheiros**: copie, mova ou elimine qualquer ficheiro entre esta PS5, USB, o NAS, uma Switch e a outra PS5; eliminar pede várias confirmações.
- **Desinstalar um jogo**, aqui ou na outra PS5; as gravações são copiadas antes.
- **SMB 2/3** (Windows, Synology, QNAP), além de FTP/FTPS; **Églantine** (Switch 2); reiniciar a consola a partir da app.
- **Ligação pela Internet** opcional e cifrada com uma PS5 longe de casa (porta 52373); na rede local, porta 52370.

## Instalação

1. Transfira `PPSA99950.zip` da [versão mais recente](https://github.com/consolecenterstudio/ps5-backup-center/releases/latest) e verifique o SHA-256 (`SHA256SUMS`).
2. Descomprima e copie a pasta `PPSA99950` para `/data/homebrew/` na consola (FTP ou USB).
3. Abra o **PS5 Backup Center** a partir do seu lançador de homebrew: a app inicia o motor sozinha. Opcional: o `…-engine.elf` da versão inicia só o motor a partir de um carregador de ELF (porta 9021).

A app procura sozinha novas versões neste repositório, anuncia-as no Início e pode instalá-las, com regresso à versão anterior.

## TV / Web

- **Início**
- **Biblioteca**
- **Progresso**
- **Dados guardados**
- **Sincro**
- **Transferências**
- **Dispositivos**
- **Tarefas**
- **Definições**

## Definições

Escolha entre 19 idiomas e oito temas. Sons, música de fundo e volume são controlos separados. Reveja fontes, elementos ignorados, utilizadores e dispositivos antes de mudar associações. As novidades permitem reler as alterações. Os créditos incluem autores, licenças e fontes dos componentes.

## Outros projetos

PS5 Center é um projeto futuro mais amplo, com âmbito e roteiro a definir em conjunto; não se limita à gestão de jogos e aplicações e ainda não foi desenvolvido. PS5 Connector explora alargar as capacidades das consolas através de conectores e soluções existentes. NAS, partilhas e USB são exemplos, não um âmbito fechado. Não há protótipo nem data anunciados.

## Apoiar

O PS5 Backup Center é gratuito e continuará a sê-lo. Se a app o ajuda, pode apoiar o desenvolvimento (na app: o ♥ no canto superior direito). Cripto abaixo: envie só pela rede indicada. Presentes, Ko-fi, Patreon e objetivos: [Support the developer](../../README.md#support-the-developer).

| Coin | Network | Address |
|---|---|---|
| BTC | Bitcoin | `16J2KqxzzAwqrbdtsBAXLcfXySH3WEqvas` |
| ETH | Ethereum (ERC20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| BNB | BNB Smart Chain (BEP20) | `0xc8bdccce6d52570e059f58f0f4c5c6199bee298d` |
| SOL | Solana | `EyiGLmxw1b1AZxhVmpfP4cXYGTDuYJaWXonvKww2hDaD` |

## Primeiros passos

- [Primeiros passos](../guides/01-start.pt-PT.md)
- [Cópias e restauro no dia a dia](../guides/02-everyday.pt-PT.md)
- [Destinos e consolas associadas](../guides/03-destinations.pt-PT.md)
- [Jogos e transferências](../guides/04-transfers.pt-PT.md)
- [Emuladores e ROMs](../guides/05-emulators.pt-PT.md)
- [Definições e atualizações](../guides/06-settings.pt-PT.md)
- [Resolver problemas](../guides/07-troubleshooting.pt-PT.md)
- [Para programadores](../guides/08-developers.pt-PT.md)
- [Projeto e apoio](../guides/09-project.pt-PT.md)
